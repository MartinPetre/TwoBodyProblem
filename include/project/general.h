#pragma once
#include "project/sphere.h"
#include "project/init.h"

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

struct Transform {
    glm::mat4 view;
    glm::mat4 projection;
};

// Function declarations
Cartesian polar_to_cartesian(Polar* p);
Vertex cartesian_to_vertex(Cartesian coords);
glm::dvec3 cartesian_to_glmvec3(Cartesian coords);
glm::dvec3 cartesian_to_screen_position(Cartesian coords);
double calculate_polar_angle(double p, double r, double ecc);
std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign);
