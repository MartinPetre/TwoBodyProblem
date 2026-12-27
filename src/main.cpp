#include <cmath>
#include <iostream>
#include <algorithm>

#include "project/init.h"
#include "project/rendering.h"
#include "project/camera.h"
#include "project/sphere.h"
#include "project/trail.h"
#include "project/general.h"
#include "project/simulator.h"
#include "project/text_renderer.h"

void processInput(GLFWwindow *window);
void update_camera_position();
void reset_camera();
void move_camera(GLFWwindow *window);

std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign);

// Camera
Camera camera(glm::dvec3(0.0f,0.0f,50.0f),
            glm::dvec3(0.0f,0.0f,0.0f));
double pitch {89.9};
double yaw {0};
double x_prev, y_prev;
bool first_camera_move {true};    
glm::dvec3 camera_origin;
Follow camera_follow{nothing};

Cartesian c_coords;
Cartesian c_coords_1;
Cartesian c_coords_2;

int main(int argc, char* argv[])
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
    Body trail_num_1{trail_vertices};
    Body trail_num_2{trail_vertices};
    Body text;
    star.VBO = planet.VBO;
    
    // Initialize glfw
    GLFWwindow* window = init_glfw();

    // Characters
    std::map <char, Character> Characters;
    load_characters(Characters);

    // Initialize bodies
    glEnable(GL_DEPTH_TEST);
    initialize_planet(planet);
    initialize_star(star);
    initialize_trail(trail_1);
    initialize_trail(trail_2);
    initialize_trail(trail_r);
    initialize_trail(trail_num_1);
    initialize_trail(trail_num_2);
    
    // General transform
    Transform transform;

    // Planet materials
    Material earth = {
        glm::dvec3{0.18f, 0.25f, 0.45f},
        glm::dvec3{0.35f, 0.55f, 0.95f},
        glm::dvec3{0.15f, 0.20f, 0.30f},
        32.0f
    };

    Material mars = {
        {0.45f, 0.15f, 0.08f},
        {0.85f, 0.25f, 0.12f},
        {0.25f, 0.20f, 0.18f},
        16.0f
    };

    // Configure shaders
    Shader planet_shader("../src/shader.vs", "../src/shader.fs");
    Shader light_shader("../src/light.vs", "../src/light.fs");
    
    Shader text_shader("../src/text.vs", "../src/text.fs");
    configure_font_shader(text_shader, text.VBO, text.VAO);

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

    // Simulator
    bool use_sim;
    State sim_state;
    Cartesian c_coords_2_num;
    Cartesian c_coords_1_num;
    Simulator sim;
    std::string solver_choice;

    if (argc < 2 || argv[1][0] == '\0') {
        use_sim = false;
    }
    else {
        solver_choice = argv[1];

        if (solver_choice != "RK4" &&
            solver_choice != "EF" &&
            solver_choice != "SE") {
            std::cerr << "Error: Invalid solver. Choose RK4, EF, or SE.\n";
            return 1;
        }

        sim.set_solver(solver_choice, dt);
        use_sim = true;
        sim.set_solver(solver_choice, dt);
        Cartesian c_vel = {
            v*sin(phi)*cos(nu) - v*cos(phi)*sin(nu),
            v*sin(phi)*sin(nu) + v*cos(phi)*cos(nu)
        };
        sim_state = {
            glm::dvec3(cartesian_to_glmvec3(c_coords)),
            glm::dvec3(cartesian_to_glmvec3(c_vel))
        };
        c_coords_2_num = {M/(m+M)*sim_state.p.x, M/(m+M)*sim_state.p.z};
        c_coords_1_num = {-m/(m+M)*sim_state.p.x, -m/(m+M)*sim_state.p.z};
    }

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
        glm::dmat4 projection    = glm::dmat4(1.0f);
        transform.projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 1000.0f);
        transform.view = camera.view;

        // Planet//
        configure_planet_material(planet_shader, earth);
        render_static(planet_shader, planet, camera, transform, cartesian_to_screen_position(c_coords_2));
        planet_shader.setVec3("lightPos", cartesian_to_screen_position(c_coords_1));

        // star //
        light_shader.use();
        glm::dvec3 star_color = glm::dvec3(0.8f, 0.8f, 1.0f);
        light_shader.setVec3("lightColor", star_color);
        render_static(light_shader, star, camera, transform, cartesian_to_screen_position(c_coords_1));
        
        // Planet trail
        if (camera_follow != Follow::planet) {
            Body trail = trail_2;
            if (camera_follow == Follow::star) {
                trail.vertices = generate_relative_trail(trail_r.vertices,c_coords_1,1);
            }
            render_dynamic(light_shader, trail, transform, glm::dvec3(earth.ambient));
        }

        // Star trail
        if (camera_follow != Follow::star) {
            Body trail = trail_1;
            if (camera_follow == Follow::planet) {
                trail.vertices = generate_relative_trail(trail_r.vertices,c_coords_2,-1);
            }
            render_dynamic(light_shader, trail, transform, glm::dvec3(star_color));
        }

        // Numerical Planet //
        if (use_sim) {
            configure_planet_material(planet_shader, mars);
            render_static(planet_shader, planet, camera, transform, cartesian_to_screen_position(c_coords_2_num));
            planet_shader.setVec3("lightPos", cartesian_to_screen_position(c_coords_1_num));
        }

        // Numerical star //
        if (use_sim) {
            light_shader.use();
            glm::dvec3 star_color = glm::dvec3(1.0f, 0.8f, 0.8f);
            light_shader.setVec3("lightColor", star_color);
            render_static(light_shader, star, camera, transform, cartesian_to_screen_position(c_coords_1_num));
        }
            
        // Numerical Planet/star trail
        if (use_sim) {
            if (camera_follow == Follow::nothing) {
                render_dynamic(light_shader, trail_num_2, transform, glm::dvec3(mars.ambient));
                render_dynamic(light_shader, trail_num_1, transform, glm::dvec3(star_color));
            }
        }

        // Render text
        if (use_sim) {
            render_text(text_shader,"Analytical",0.03*SCR_WIDTH, 0.9*SCR_HEIGHT, 0.8f, glm::vec3(0.5f,0.5,1.0f), Characters, text.VAO, text.VBO);
            render_text(text_shader, sim.solver_name,0.03*SCR_WIDTH, 0.82*SCR_HEIGHT, 0.8f, glm::vec3(1.0f,0.5,0.5f), Characters, text.VAO, text.VBO);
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

        // Simulate
        if (use_sim) {
            sim_state = sim.step(sim_state);
            // obtain absolute planet position
            c_coords_2_num = {M/(m+M)*sim_state.p.x, M/(m+M)*sim_state.p.z};
            c_coords_1_num = {-m/(m+M)*sim_state.p.x, -m/(m+M)*sim_state.p.z};
            update_trail(trail_num_2.vertices, cartesian_to_vertex(c_coords_2_num));
            update_trail(trail_num_1.vertices, cartesian_to_vertex(c_coords_1_num));
        }
        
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
            camera_origin = glm::dvec3(0.0f, 0.0f, 0.0f);
            break;
        case (Follow::planet):
            camera_origin = cartesian_to_screen_position(c_coords_2);
            break;
        case (Follow::star):
            camera_origin = cartesian_to_screen_position(c_coords_1);
            break;
    };

    camera.position = camera_origin + glm::dvec3(
        camera.distance*sin(yaw*M_PI/180)*cos(pitch*M_PI/180),
        camera.distance*sin(pitch*M_PI/180),
        camera.distance*cos(yaw*M_PI/180)*cos(pitch*M_PI/180)
    );

    camera.update_view(camera_origin);
}

void reset_camera()
{
    yaw = 0;
    pitch = 89.9;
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
    pitch = std::clamp(pitch, -89.9, 89.9);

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