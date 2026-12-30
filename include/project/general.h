#pragma once

#include "project/types.h"

// window size
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;
const double coords_to_scr_factor = 5;

// Function declarations
Cartesian polar_to_cartesian(Polar* p);
Vertex cartesian_to_vertex(Cartesian coords);
glm::dvec3 cartesian_to_glmvec3(Cartesian coords);
glm::dvec3 cartesian_to_screen_position(Cartesian coords);
double calculate_polar_angle(double p, double r, double ecc);
std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign);