#ifndef RENDERER_H
#define RENDERER_H

#include <shader/shader_m.h>
#include "project/sphere.h"

void configure_shader(Shader &shader, Shader &light_shader, unsigned int &VBO, unsigned int &VAO,  unsigned int &light_VAO, std::vector<Vertex> vertices);
void render_body(unsigned int &VAO);

#endif