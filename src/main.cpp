#include <cmath>
#include <iostream>
#include <algorithm>
#include "project/init.h"
#include "project/rendering.h"
#include "project/camera.h"
#include "project/sphere.h"
#include "project/trail.h"
#include "project/general.h"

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
    
    // General transform
    Transform transform;

    // Planet materials
    Material earth = {
        glm::vec3{0.18f, 0.25f, 0.45f},
        glm::vec3{0.35f, 0.55f, 0.95f},
        glm::vec3{0.15f, 0.20f, 0.30f},
        32.0f
    };

    // Configure shaders
    Shader planet_shader("../src/shader.vs", "../src/shader.fs");
    configure_planet_material(planet_shader, earth);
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
        transform.projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 1000.0f);
        transform.view = camera.view;
        
        // Planet //
        render_static(planet_shader, planet, camera, transform, cartesian_to_glmvec3(c_coords_2));
        planet_shader.setVec3("lightPos", cartesian_to_glmvec3(c_coords_1));

        // star //
        light_shader.use();
        glm::vec3 star_color = glm::vec3(1.0f, 0.96f, 0.9f);
        light_shader.setVec3("lightColor", star_color);
        render_static(light_shader, star, camera, transform, cartesian_to_glmvec3(c_coords_1));
        
        // Star trail
        if (camera_follow != Follow::star) {
            Body trail = trail_1;
            if (camera_follow == Follow::planet) {
                trail.vertices = generate_relative_trail(trail_r.vertices,c_coords_2,-1);
            }
            render_dynamic(light_shader, trail, transform, glm::vec3(1.0f, 0.96f, 0.9f));
        }
        
        // Planet trail
        if (camera_follow != Follow::planet) {
            Body trail = trail_2;
            if (camera_follow == Follow::star) {
                trail.vertices = generate_relative_trail(trail_r.vertices,c_coords_1,1);
            }
            render_dynamic(light_shader, trail, transform, glm::vec3(0.18f, 0.25f, 0.45f));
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

        // Update trails
        update_trail(trail_1.vertices, cartesian_to_vertex(c_coords_1));
        update_trail(trail_2.vertices, cartesian_to_vertex(c_coords_2));
        update_trail(trail_r.vertices, cartesian_to_vertex(c_coords));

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

    camera.update_view(camera_origin);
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

std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign) {
    std::vector<Vertex> relative_trail = trail;
    for (int i = 0; i < trail.size(); i++) {
        relative_trail[i] = {sign*relative_trail[i].x + cartesian_to_vertex(c_coords_x).x,
            sign*relative_trail[i].y + cartesian_to_vertex(c_coords_x).y,
            sign*relative_trail[i].z + cartesian_to_vertex(c_coords_x).z};
    }
    return relative_trail;
}