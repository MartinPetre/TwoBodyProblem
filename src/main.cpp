#include <cmath>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include "project/init.h"
#include "project/configuration.h"
#include "project/camera.h"
#include "project/sphere.h"
#include "project/trail.h"

struct Polar {
    double angle;
    double radius;
};

struct Cartesian {
    double x;
    double y;
};

enum Follow {
    planet,
    star,
    nothing
};

// Function declarations
Cartesian polar_to_cartesian(Polar* p);
Vertex cartesian_to_vertex(Cartesian coords);
double calculate_polar_angle(double p, double r, double ecc);

void processInput(GLFWwindow *window);
void update_camera_position();
void reset_camera();
void move_camera(GLFWwindow *window);

std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign);

// Camera
Camera camera(glm::vec3(0.0f,0.0f,50.0f),
            glm::vec3(0.0f,0.0f,0.0f));
double pitch {89};
double yaw {0};
double x_prev, y_prev;
bool first_camera_move {true};    
glm::vec3 camera_origin;
Follow camera_follow{nothing};

Cartesian c_coords;
Cartesian c_coords_1;
Cartesian c_coords_2;

int main()
{
    // Create vertices
    int lat_div = 50;
    int lon_div = 100;
    std::vector<Vertex> sphere_mesh = create_unit_sphere_mesh(lat_div, lon_div);
    std::vector<Vertex> sphere_vertices = mesh_to_vertices(sphere_mesh, lat_div, lon_div);
    std::vector<Vertex> trail_vertices;

    Body planet{sphere_vertices};
    Body star{sphere_vertices};
    Body trail_1{trail_vertices};
    Body trail_2{trail_vertices};
    Body trail_r{trail_vertices};
    star.VBO = planet.VBO;

    // Initialize glfw
    GLFWwindow* window = init_glfw();
    
    // Initialize bodies
    glEnable(GL_DEPTH_TEST);
    initialize_planet(planet);
    initialize_star(star);
    initialize_trail(trail_1);
    initialize_trail(trail_2);
    initialize_trail(trail_r);
    
    // Configure shaders
    Shader planet_shader("../src/shader.vs", "../src/shader.fs");
    configure_planet_shader(planet_shader);
    Shader light_shader("../src/light.vs", "../src/light.fs");

    // Always working with canonical units
    double M{1};
    double m{0.5};
    double mu{G*(M+m)};
    // Initial condition
    double r {2.0}; // initial relative distance [DU]
    double phi {0.2}; // intial flight-path angle [rad]
    double v {1.0}; // inital relative speed [1 DU/TU]
    double nu_dot = v*cos(phi)/r;
    
    double dt = 0.1; // TU

    double const h {r*v*cos(phi)}; // specific angular momentum
    double const p {h*h/mu};
    double const E {v*v/2 - mu/r};
    double const ecc {sqrt(1+2*E*h*h/(mu*mu))};
    
    double nu = calculate_polar_angle(p, r, ecc);

    std::cout << "Eccentricity of orbit: " << ecc <<'\n';

    Polar p_coords = {nu, r};
    c_coords = polar_to_cartesian(&p_coords);
    c_coords_1 = {-m/(m+M)*c_coords.x, -m/(m+M)*c_coords.y};
    c_coords_2 = {M/(m+M)*c_coords.x, M/(m+M)*c_coords.y};

    //callbacks
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);
    
        // render
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // also clear the depth buffer now!

        // General Transformation
        glm::mat4 projection    = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 1000.0f);
        glm::mat4 view = camera.view;
        
        // Planet //
        // activate shader
        planet_shader.use();
        // create transformations
        glm::mat4 modelp        = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        modelp = glm::translate(modelp, glm::vec3(coords_to_scr_factor*c_coords_2.x,
                                                0, coords_to_scr_factor*c_coords_2.y));
        modelp = glm::scale(modelp, glm::vec3(1.0f));
        planet_shader.setMat4("model", modelp);
        planet_shader.setMat4("view", view);
        planet_shader.setMat4("projection", projection);
        planet_shader.setVec3("viewPos", camera.position);
        glm::vec3 light_pos = glm::vec3(coords_to_scr_factor*c_coords_1.x,
                                        0, coords_to_scr_factor*c_coords_1.y);
        planet_shader.setVec3("lightPos", light_pos);
        // render
        glBindVertexArray(planet.VAO);
        glDrawArrays(GL_TRIANGLES, 0, planet.vertices.size()/2);

        // star //
        // Create transformations
        glm::mat4 model_1 = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        model_1 = glm::translate(model_1, glm::vec3(coords_to_scr_factor*c_coords_1.x,
                                                0, coords_to_scr_factor*c_coords_1.y));
        model_1 = glm::scale(model_1, glm::vec3(1.2f));
        // render
        light_shader.use();
        glm::vec3 star_color = glm::vec3(1.0f, 0.96f, 0.9f);
        light_shader.setVec3("lightColor", star_color);
        light_shader.setMat4("model", model_1);
        light_shader.setMat4("view", view);
        light_shader.setMat4("projection", projection);
        glBindVertexArray(star.VAO);
        glDrawArrays(GL_TRIANGLES, 0, star.vertices.size()/2);

        // Update trails
        update_trail(trail_1.vertices, cartesian_to_vertex(c_coords_1));
        update_trail(trail_2.vertices, cartesian_to_vertex(c_coords_2));
        update_trail(trail_r.vertices, cartesian_to_vertex(c_coords));

        // Star trail
        if (camera_follow != Follow::star) {
            Body trail;
            if (camera_follow == Follow::planet) {
                trail.vertices = generate_relative_trail(trail_r.vertices,c_coords_2,-1);
            }
            else {
                trail = trail_1;
            }
            light_shader.use();
            glm::vec3 trail_color = glm::vec3(1.0f, 0.96f, 0.9f);
            light_shader.setVec3("lightColor", trail_color);
            light_shader.setMat4("model", glm::mat4(1.0f));
            light_shader.setMat4("view", view);
            light_shader.setMat4("projection", projection);
            glBindVertexArray(trail_r.VAO);
            glBindBuffer(GL_ARRAY_BUFFER, trail_r.VBO);
            glBufferSubData(
                GL_ARRAY_BUFFER,
                0,
                trail.vertices.size() * sizeof(Vertex),
                trail.vertices.data()
            );
            glDrawArrays(GL_LINE_STRIP,0,static_cast<GLsizei>(trail.vertices.size()));
        }
        
        // Planet trail
        if (camera_follow != Follow::planet) {
            Body trail;
            if (camera_follow == Follow::star) {
                trail.vertices = generate_relative_trail(trail_r.vertices,c_coords_1,1);
            }
            else {
                trail = trail_2;
            }
            light_shader.use();
            glm::vec3 trail_color = glm::vec3(0.18f, 0.25f, 0.45f);
            light_shader.setVec3("lightColor", trail_color);
            light_shader.setMat4("model", glm::mat4(1.0f));
            light_shader.setMat4("view", view);
            light_shader.setMat4("projection", projection);
            glBindVertexArray(trail_r.VAO);
            glBindBuffer(GL_ARRAY_BUFFER, trail_r.VBO);
            glBufferSubData(
                GL_ARRAY_BUFFER,
                0,
                trail.vertices.size() * sizeof(Vertex),
                trail.vertices.data()
            );
            glDrawArrays(GL_LINE_STRIP,0,static_cast<GLsizei>(trail.vertices.size()));
        }

        // Astrodynamics
        nu = nu + dt*nu_dot;
        r = p/(1+ecc*cos(nu));
        v = sqrt(2*(E+mu/r));
        phi = acos(std::clamp(h/(r*v), -1.0, 1.0));
        nu_dot = v*cos(phi)/r;
        p_coords = {nu, r};
        c_coords = polar_to_cartesian(&p_coords);
        c_coords_1 = {-m/(m+M)*c_coords.x, -m/(m+M)*c_coords.y};
        c_coords_2 = {M/(m+M)*c_coords.x, M/(m+M)*c_coords.y};

        // glfw: swap buffers and poll IO events (keys pressed/released)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteBuffers(1, &planet.VBO);
    glDeleteBuffers(1, &trail_1.VBO);
    glDeleteBuffers(1, &trail_2.VBO);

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
    // Exit cmd
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Reset Camera
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        reset_camera();

    // Move Camera
    move_camera(window);
}

void update_camera_position()
{
    switch (camera_follow) {
        case (Follow::nothing):
            camera_origin = glm::vec3(0.0f, 0.0f, 0.0f);
            break;
        case (Follow::planet):
            camera_origin = glm::vec3(coords_to_scr_factor*c_coords_2.x,
                                      0, coords_to_scr_factor*c_coords_2.y);
            break;
        case (Follow::star):
            camera_origin = glm::vec3(coords_to_scr_factor*c_coords_1.x,
                                      0, coords_to_scr_factor*c_coords_1.y);
            break;
    };

    camera.position = camera_origin + glm::vec3(
        camera.distance*sin(yaw*M_PI/180)*cos(pitch*M_PI/180),
        camera.distance*sin(pitch*M_PI/180),
        camera.distance*cos(yaw*M_PI/180)*cos(pitch*M_PI/180)
    );

    camera.updateView(camera_origin);
}

void reset_camera()
{
    yaw = 0;
    pitch = 89;
    update_camera_position();
}

void move_camera(GLFWwindow *window)
{
    double delta_x = 0;
    double delta_y = 0;
    double sensitivity = 1;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        delta_y = 1;
    }
    else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        delta_y = -1;
    }
    pitch += sensitivity*delta_y;
    pitch = std::clamp(pitch, -89.0, 89.0);

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        delta_x = -1;
    }
    else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        delta_x = 1;
    }
    yaw += sensitivity*delta_x;

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        camera.distance -= 0.5;       
    }
    else if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        camera.distance += 0.5;
    }
    camera.distance = std::clamp(camera.distance, 10.0, 100.0);

    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        camera_follow = planet;
    }
    else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
        camera_follow = star;
    }
    else if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
        camera_follow = nothing;
    }
    
    update_camera_position();   
}

Vertex cartesian_to_vertex(Cartesian coords) {
    Vertex vertex;
    vertex.x = coords_to_scr_factor*coords.x;
    vertex.y = 0;
    vertex.z = coords_to_scr_factor*coords.y;
    return vertex;
}

std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign) {
    std::vector<Vertex> relative_trail = trail;
    for (int i = 0; i < trail.size(); i++) {
        relative_trail[i] = {sign*relative_trail[i].x + cartesian_to_vertex(c_coords_x).x,
            sign*relative_trail[i].y + cartesian_to_vertex(c_coords_x).y,
            sign*relative_trail[i].z + cartesian_to_vertex(c_coords_x).z};
    }
    return relative_trail;
}