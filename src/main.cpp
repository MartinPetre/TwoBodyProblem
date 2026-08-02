#include <cmath>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include "project/init.h"
#include "project/renderer.h"
#include "project/camera.h"
#include "project/sphere.h"

struct Polar {
    double angle;
    double radius;
};

struct Cartesian {
    double x;
    double y;
};

// Function declarations
Cartesian polar_to_cartesian(Polar* p);
double calculate_polar_angle(double p, double r, double ecc);
void processInput(GLFWwindow *window);
void mouse_callback(GLFWwindow* window, double x, double y);
void scroll_callback(GLFWwindow* window, double x, double y);

// Camera
Camera camera(glm::vec3(0.0f,0.0f,5.0f),
            glm::vec3(0.0f,0.0f,0.0f));
double pitch {0};
double yaw {0};
double x_prev, y_prev;
bool first_mouse {true};
    
int main()
{
    // Create vertices
    int lat_div = 50;
    int lon_div = 100;
    std::vector<Vertex> mesh = create_unit_sphere_mesh(lat_div, lon_div);
    std::vector<Vertex> vertices = mesh_to_vertices(mesh, lat_div, lon_div);

    // Initialize glfw
    GLFWwindow* window = init_glfw();
    
    // Configure shaders
    unsigned int VBO, VAO, light_VAO;
    Shader shader("../src/shader.vs", "../src/shader.fs");
    Shader light_shader("../src/light.vs", "../src/light.fs");
    configure_shader(shader, light_shader, VBO, VAO, light_VAO, vertices);

    // Always working with canonical units
    double M{1};
    double m{0.0};
    double mu{G*(M+m)};
    // Initial condition
    double r {1.0}; // initial relative distance [DU]
    double phi {0}; // intial flight-path angle [rad]
    double v {1.2}; // inital speed [1 DU/TU]
    double nu_dot = v*cos(phi)/r;
    
    double dt = 0.1; // TU

    double const h {r*v*cos(phi)}; // specific angular momentum
    double const p {h*h/mu};
    double const E {v*v/2 - mu/r};
    double const ecc {sqrt(1+2*E*h*h/(mu*mu))};
    
    double nu = calculate_polar_angle(p, r, ecc);

    std::cout << "Eccentricity of orbit: " << ecc <<'\n';

    Polar p_coords = {nu, r};
    Cartesian c_coords = polar_to_cartesian(&p_coords);
    Cartesian c_coords_1 = {-M/(m+M)*c_coords.x, -M/(m+M)*c_coords.y};
    Cartesian c_coords_2 = {m/(m+M)*c_coords.x, m/(m+M)*c_coords.y};

    //callbacks
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);
    
        // render
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // also clear the depth buffer now!

        // activate shader
        shader.use();

        // create transformations
        glm::mat4 model_1        = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        glm::mat4 model_2        = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        model_1 = glm::scale(model_1, glm::vec3(0.2f));
        model_2 = glm::scale(model_2, glm::vec3(0.1f));
        glm::mat4 projection    = glm::mat4(1.0f);
        glm::mat4 view = camera.view;
        projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("viewPos", camera.position);
        glm::vec3 light_pos = glm::vec3(coords_to_scr_factor*c_coords_1.x,
                                        0, coords_to_scr_factor*c_coords_1.y);
        shader.setVec3("lightPos", light_pos);

        // render body 2
        model_2 = glm::translate(model_2, glm::vec3(coords_to_scr_factor*c_coords_2.x,
                                                0, coords_to_scr_factor*c_coords_2.y));
        shader.setMat4("model", model_2);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size()/2);

        // render body 1
        light_shader.use();
        model_1 = glm::translate(model_1, glm::vec3(coords_to_scr_factor*c_coords_1.x,
                                                0, coords_to_scr_factor*c_coords_1.y));
        light_shader.setMat4("model", model_1);
        light_shader.setMat4("view", view);
        light_shader.setMat4("projection", projection);

        glBindVertexArray(light_VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size()/2);

        nu = nu + dt*nu_dot;
        r = p/(1+ecc*cos(nu));
        v = sqrt(2*(E+mu/r));
        phi = acos(std::clamp(h/(r*v), -1.0, 1.0));
        nu_dot = v*cos(phi)/r;
        p_coords = {nu, r};
        c_coords = polar_to_cartesian(&p_coords);
        c_coords_1 = {-m/(m+M)*c_coords.x, -m/(m+M)*c_coords.y};
        c_coords_2 = {M/(m+M)*c_coords.x, M/(m+M)*c_coords.y};

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteBuffers(1, &VBO);

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

Cartesian polar_to_cartesian(Polar* p)
{
    Cartesian c;
    c.x = p->radius*cos(p->angle);
    c.y = p->radius*sin(p->angle);

    return c;
}

double calculate_polar_angle(double p, double r, double ecc)
{
    if (ecc == 0)
        return 0;
    else
        return acos(std::clamp((p/r - 1.0)/ecc, -1.0, 1.0)); //clamp due to floating point error causing cos(-1.00...001) = nan
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void mouse_callback(GLFWwindow* window, double x, double y)
{
    if (first_mouse)
    {
        x_prev = x;
        y_prev = y;
        first_mouse = false;
    }
    double delta_x = x - x_prev;
    double delta_y = -(y - y_prev);
    double sensitivity = 0.5;
    
    pitch += sensitivity*delta_y;
    yaw += sensitivity*delta_x;

    pitch = std::clamp(pitch, -89.0, 89.0);

    glm::vec3 position = {camera.distance*sin(yaw*M_PI/180)*cos(pitch*M_PI/180),
                          camera.distance*sin(pitch*M_PI/180),
                          camera.distance*cos(yaw*M_PI/180)*cos(pitch*M_PI/180)};
    std::cout << yaw << ", " << pitch << std::endl;

    std::cout << position.x << ", " << position.y << ", " << position.z << std::endl;

    x_prev = x;
    y_prev = y;

    camera.position = position;
    camera.updateView();
}

void scroll_callback(GLFWwindow* window, double x, double y)
{
    std::cout << "scroll: "<< y << std::endl;
}