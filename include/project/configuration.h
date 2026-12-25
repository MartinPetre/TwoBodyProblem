#pragma once

#include <shader/shader_m.h>
#include "project/sphere.h"



struct Body {
    std::vector<Vertex> vertices;
    unsigned int VAO, VBO;
};

void configure_planet_shader(Shader &shader);
void initialize_planet(Body &body);
void initialize_star(Body &body);
void initialize_trail(Body &body);