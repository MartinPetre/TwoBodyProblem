#include <project/sphere.h>
#include "project/init.h"

std::vector<Vertex> create_unit_sphere_mesh(int const lat_div, int const lon_div)
{   
    double lat_res = M_PI/lat_div;
    double lon_res = 2*M_PI/lon_div;
    double x, y, z;
    double rx = 1;
    double ry = 1;
    double rz = 1;

    std::vector<Vertex> mesh((lat_div+1)*lon_div);
    int lat_idx {0};

    for (double lat = 0; lat <= M_PI; lat += lat_res)
    {
        int lon_idx {0};
        for (double lon = 0; lon < 2*M_PI; lon += lon_res)
        { 
            x = rx*sin(lat)*cos(lon);
            y = ry*sin(lat)*sin(lon);
            z = rz*cos(lat);
            mesh[lat_idx*lon_div+lon_idx] = {x,y,z};
            lon_idx++;
        }
        lat_idx++;
    }
    return mesh;
}

std::vector<Vertex> mesh_to_vertices(std::vector<Vertex> &mesh, int const lat_div, int const lon_div)
{
    std::vector<Vertex> vertices;
    int triangle_idx = 0;

    // Create internal quads
    for (int lat_idx = 1; lat_idx < lat_div-1; lat_idx++) //All except poles
    {
        for (int lon_idx = 0; lon_idx < lon_div; lon_idx++)
        {
            Quad quad = {mesh[lat_idx*lon_div+lon_idx],
                        mesh[lat_idx*lon_div+(lon_idx+1)%(lon_div)],
                        mesh[(lat_idx+1)*lon_div+lon_idx],
                        mesh[(lat_idx+1)*lon_div+(lon_idx+1)%(lon_div)]};
            
            // Convert quad to triangles and add them to vertex vector
            std::vector<Vertex> triangles_vertices = quad_to_vertices(quad);
            vertices.insert(vertices.end(), triangles_vertices.begin(), triangles_vertices.end());
        }
    }

    // Take care of poles
    int lat_idx = 1; //north pole
    for (int lon_idx = 0; lon_idx < lon_div; lon_idx++)
    {
        std::vector<Vertex> triangle_vertices = {mesh[lat_idx*lon_div+lon_idx],
                                        mesh[lat_idx*lon_div+(lon_idx+1)%lon_div],
                                        mesh[(lat_idx-1)*lon_div+lon_idx]};
        Vertex normal = calculate_triangle_normal(triangle_vertices);

        std::vector<Vertex> vertices_normal_paired = pair_vertices_and_normal(triangle_vertices,normal);

        vertices.insert(vertices.end(), vertices_normal_paired.begin(), vertices_normal_paired.end());
    }

    lat_idx = lat_div; //south pole
    for (int lon_idx = 0; lon_idx < lon_div; lon_idx++)
    {
        std::vector<Vertex> triangle_vertices = {mesh[(lat_idx-1)*lon_div+lon_idx],
                                        mesh[(lat_idx-1)*lon_div+(lon_idx+1)%lon_div],
                                        mesh[lat_idx*lon_div+lon_idx]};
        Vertex normal = calculate_triangle_normal(triangle_vertices);

        std::vector<Vertex> vertices_normal_paired = pair_vertices_and_normal(triangle_vertices,normal);

        vertices.insert(vertices.end(), vertices_normal_paired.begin(), vertices_normal_paired.end());
    }
    
    return vertices;
}

std::vector<Vertex> quad_to_vertices(Quad quad)
{
    std::vector<Vertex> vertices; //two triangles of 3 vertices each + 1 normal vectors for each triangle vertex
    
    std::vector<Vertex> first_triangle = {quad.topleft, quad.botright, quad.botleft};
    Vertex normal_first_triangle = calculate_triangle_normal(first_triangle);
    std::vector<Vertex> vertices_paired = pair_vertices_and_normal(first_triangle, normal_first_triangle);
    vertices.insert(vertices.end(),vertices_paired.begin(), vertices_paired.end());

    std::vector<Vertex> second_triangle = {quad.topleft, quad.topright, quad.botright};
    Vertex normal_second_triangle = calculate_triangle_normal(second_triangle);
    vertices_paired = pair_vertices_and_normal(second_triangle, normal_second_triangle);
    vertices.insert(vertices.end(),vertices_paired.begin(), vertices_paired.end());

    return vertices;
}

Vertex calculate_triangle_normal(std::vector<Vertex> triangle)
{
    glm::vec3 v1 = glm::vec3(triangle[1].x,triangle[1].y,triangle[1].z) -
                    glm::vec3(triangle[0].x,triangle[0].y,triangle[0].z);
    glm::vec3 v2 = glm::vec3(triangle[2].x,triangle[2].y,triangle[2].z) -
                    glm::vec3(triangle[0].x,triangle[0].y,triangle[0].z);

    glm::vec3 n = glm::normalize(glm::cross(v2,v1));
    Vertex normal = {n.x,n.y,n.z};
    
    return normal;
}

std::vector<Vertex> pair_vertices_and_normal(std::vector<Vertex> v, Vertex normal)
{
    std::vector <Vertex> vertices(v.size()*2);

    for (int i = 0; i < vertices.size(); i+=2)
    {
        vertices[i] = v[i/2];
        vertices[i+1] = normal;
    }

    return vertices;
}