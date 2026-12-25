#pragma once

#include <shader/shader_m.h>
#include "project/sphere.h"
#include "project/general.h"
#include "project/camera.h"

struct Material {
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    double shininess;
};

struct Body {
    std::vector<Vertex> vertices;
    unsigned int VAO, VBO;
};

void configure_planet_material(Shader &shader, Material material);
void initialize_planet(Body &body);
void initialize_star(Body &body);
void initialize_trail(Body &body);
void render_static(Shader &shader, Body body, Camera camera, Transform transform, glm::vec3 pos);
void render_dynamic(Shader &shader, Body &body, Transform &transform, glm::vec3 color);