#include "project/camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>
#include <algorithm>

Camera::Camera(glm::dvec3 p, glm::dvec3 t)
{
    pitch = 89.9;
    yaw = 0;
    follow = Follow::nothing;

    position = p;
    target = t;
    origin = t;
    direction = target - position;
    distance = glm::length(direction);
    right = glm::normalize(glm::cross(direction,glm::dvec3(0.0f,1.0f,0.0f)));
    up = glm::cross(right, direction);
    view = glm::lookAt(position, position + direction, up);
}

void Camera::update_view()
{
    direction = glm::normalize(target - position);
    // distance = glm::length(direction);
    right = glm::normalize(glm::cross(direction,glm::dvec3(0.0f,1.0f,0.0f)));
    up = glm::cross(right, direction);
    view = glm::lookAt(position, position + direction, up);
}

void Camera::update_camera()
{
    double p = glm::radians(pitch);
    double y = glm::radians(yaw);

    position = target + distance * glm::dvec3(
        sin(y)*cos(p),
        sin(p),
        cos(y)*cos(p)
    );

    update_view();
}

void Camera::reset_camera()
{
    yaw = 0;
    pitch = 89.9;
    update_camera();
}

void Camera::move_camera_w_input(GLFWwindow *window, glm::dvec3 planet_pos, glm::dvec3 star_pos)
{
    double delta_y = 0;
    double sensitivity = 1;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        delta_y = 1;
    }
    else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        delta_y = -1;
    }
    pitch += sensitivity*delta_y;
    pitch = std::clamp(pitch, -89.9, 89.9);

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        distance -= 0.5;       
    }
    else if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        distance += 0.5;
    }
    distance = std::clamp(distance, 10.0, 100.0);

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    follow = Follow::nothing;

    else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        follow = Follow::planet;

    else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        follow = Follow::star;
        
    // Update camera origin
    switch (follow)
    {
        case Follow::nothing: target = origin; break;
        case Follow::planet:  target = planet_pos; break;
        case Follow::star:    target = star_pos; break;
    }
    update_camera();
};