#pragma once

#include <cmath>
#include <iostream>
#include <vector>

struct Vertex{
    double x;
    double y;
    double z;
};

struct Quad{
    Vertex topleft;
    Vertex topright;
    Vertex botleft;
    Vertex botright;
};

std::vector<Vertex> create_unit_sphere_mesh(int const lat_div, int const lon_div);
std::vector<Vertex> mesh_to_vertices(std::vector<Vertex> &mesh, int const lat_div, int const lon_div);
std::vector<Vertex> quad_to_vertices(Quad quad);
Vertex calculate_triangle_normal(std::vector<Vertex> triangle);
std::vector<Vertex> pair_vertices_and_normal(std::vector<Vertex> v, Vertex normal);