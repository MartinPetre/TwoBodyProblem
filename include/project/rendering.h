#pragma once
#include <shader/shader_m.h>
#include "project/types.h"
#include "project/material.h"

struct GLFWwindow;
class Camera;

void configure_planet_material(Shader &shader, Material material);
void initialize_planet(Body &body);
void initialize_star(Body &body);
void initialize_trail(Body &body);
void render_static(Shader &shader, Body body, Camera camera, Transform transform, glm::vec3 pos);
void render_dynamic(Shader &shader, Body &body, Transform &transform, glm::vec3 color);
GLFWwindow* init_glfw();
void framebuffer_size_callback(GLFWwindow* window, int width, int height);