#pragma once

#include <cmath>
#include <iostream>
#include <vector>
#include "project/types.h"

std::vector<Vertex> create_unit_sphere_mesh(int lat_div, int lon_div);
std::vector<Vertex> mesh_to_vertices(std::vector<Vertex> const& mesh, int lat_div, int lon_div);
Vertex calculate_triangle_normal(std::vector<Vertex> const& triangle);
std::vector<Vertex> pair_vertices_and_normal(std::vector<Vertex> const& vertices, Vertex const& normal);