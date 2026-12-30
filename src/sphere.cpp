
#include <project/sphere.h>

#include <cmath>
#include <stdexcept>
#include <vector>
#include "project/types.h"

std::vector<Vertex> create_unit_sphere_mesh(int const lat_div,int const lon_div) {
    if (lat_div < 2 || lon_div < 3)
        throw std::invalid_argument("Invalid sphere resolution");

    int const stride = lon_div + 1;

    std::vector<Vertex> mesh((lat_div + 1) * stride);

    double const lat_res = M_PI / lat_div;
    double const lon_res = 2.0 * M_PI / lon_div;

    for (int i = 0; i <= lat_div; ++i)
    {
        double const lat = i * lat_res;

        for (int j = 0; j <= lon_div; ++j)
        {
            double const lon = j * lon_res;

            double const x = std::sin(lat) * std::cos(lon);
            double const y = std::sin(lat) * std::sin(lon);
            double const z = std::cos(lat);

            mesh[i * stride + j] = {x, y, z};
        }
    }

    return mesh;
}


std::vector<Vertex> mesh_to_vertices(std::vector<Vertex> const& mesh, int const lat_div, int const lon_div) {
    int const stride = lon_div + 1;

    if (lat_div < 2 || lon_div < 3 ||
        mesh.size() != static_cast<std::size_t>((lat_div + 1) * stride))
    {
        throw std::invalid_argument("Invalid sphere mesh");
    }

    std::vector<Vertex> vertices;
    vertices.reserve( static_cast<std::size_t>(lat_div) * lon_div * 6 * 2);

    auto add_vertex = [&vertices](Vertex const& position)
    {
        // On a unit sphere, the normalized position is the surface normal.
        glm::vec3 normal = glm::normalize(glm::vec3(position.x, position.y, position.z));
        vertices.push_back(position);
        vertices.push_back({normal.x, normal.y, normal.z});
    };

    auto add_triangle = [&add_vertex](
        Vertex const& a,
        Vertex const& b,
        Vertex const& c)
    {
        add_vertex(a);
        add_vertex(b);
        add_vertex(c);
    };

    for (int i = 0; i < lat_div; ++i)
    {
        for (int j = 0; j < lon_div; ++j)
        {
            Vertex const& top_left =
                mesh[i * stride + j];

            Vertex const& top_right =
                mesh[i * stride + j + 1];

            Vertex const& bottom_left =
                mesh[(i + 1) * stride + j];

            Vertex const& bottom_right =
                mesh[(i + 1) * stride + j + 1];

            // Skip degenerate triangles at the north and south poles.
            if (i != 0)
                add_triangle(top_left, bottom_left, top_right);

            if (i != lat_div - 1)
                add_triangle(top_right, bottom_left, bottom_right);
        }
    }

    return vertices;
}

Vertex calculate_triangle_normal(std::vector<Vertex> const& triangle) {
    if (triangle.size() != 3)
        throw std::invalid_argument("Triangle must contain 3 vertices");

    glm::vec3 a(triangle[0].x, triangle[0].y, triangle[0].z);
    glm::vec3 b(triangle[1].x, triangle[1].y, triangle[1].z);
    glm::vec3 c(triangle[2].x, triangle[2].y, triangle[2].z);

    glm::vec3 normal = glm::normalize(
        glm::cross(b - a, c - a)
    );

    return {normal.x, normal.y, normal.z};
}

std::vector<Vertex> pair_vertices_and_normal(std::vector<Vertex> const& vertices, Vertex const& normal) {
    std::vector<Vertex> result;
    result.reserve(vertices.size() * 2);

    for (Vertex const& vertex : vertices)
    {
        result.push_back(vertex);
        result.push_back(normal);
    }

    return result;
}