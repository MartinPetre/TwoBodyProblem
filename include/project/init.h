#ifndef INIT_H
#define INIT_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

// window size
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;
const float coords_to_scr_factor = 5;

GLFWwindow* init_glfw();
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

const double G {1}; //Gravitational constant in canonical units [DU^3/(TU*Msun)]
// const double G{6.6743e-11}; //Gravitational constant
// const double earth_mass{5.97219e24};
// const double solar_mass{1.9891e30};

#endif