#include "project/general.h"

#include "project/material.h"
#include "project/rendering.h"
#include <GLFW/glfw3.h>
#include <algorithm>

Vertex cartesian_to_vertex(Cartesian coords) {
    Vertex vertex;
    vertex.x = coords_to_scr_factor*coords.x;
    vertex.y = 0;
    vertex.z = coords_to_scr_factor*coords.y;
    return vertex;
}

glm::dvec3 cartesian_to_glmvec3(Cartesian coords) {
    glm::dvec3 vector;
    vector.x = coords.x;
    vector.y = 0;
    vector.z = coords.y;
    return vector;
}

glm::dvec3 cartesian_to_screen_position(Cartesian coords) {
    glm::dvec3 vector;
    vector.x = coords_to_scr_factor*coords.x;
    vector.y = 0;
    vector.z = coords_to_scr_factor*coords.y;
    return vector;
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

std::vector<Vertex> generate_relative_trail(std::vector<Vertex> trail, Cartesian c_coords_x, double sign) {
    std::vector<Vertex> relative_trail = trail;
    for (int i = 0; i < trail.size(); i++) {
        relative_trail[i] = {sign*relative_trail[i].x + cartesian_to_vertex(c_coords_x).x,
            sign*relative_trail[i].y + cartesian_to_vertex(c_coords_x).y,
            sign*relative_trail[i].z + cartesian_to_vertex(c_coords_x).z};
    }
    return relative_trail;
}

    // Planet materials
const Material earth = {
        glm::dvec3{0.18f, 0.25f, 0.45f},
        glm::dvec3{0.35f, 0.55f, 0.95f},
        glm::dvec3{0.15f, 0.20f, 0.30f},
        32.0f
    };

const Material mars = {
        {0.45f, 0.15f, 0.08f},
        {0.85f, 0.25f, 0.12f},
        {0.25f, 0.20f, 0.18f},
        16.0f
    };
