#pragma once
#include <glm/glm.hpp>
#include <vector>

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

struct Body {
    std::vector<Vertex> vertices;
    unsigned int VAO, VBO;
};