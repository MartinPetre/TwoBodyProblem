#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
    public:
        glm::vec3 position;
        glm::vec3 target;
        glm::vec3 direction;
        glm::vec3 right;
        glm::vec3 up;
        glm::mat4 view;
        double distance;

        Camera(glm::vec3 p, glm::vec3 t);
        void updateView(glm::vec3 target);
};

Camera::Camera(glm::vec3 p, glm::vec3 t)
{
    position = p;
    target = t;
    direction = target - position;
    distance = glm::length(direction);
    right = glm::normalize(glm::cross(direction,glm::vec3(0.0f,1.0f,0.0f)));
    up = glm::cross(right, direction);
    view = glm::lookAt(position, position + direction, up);
}

void Camera::updateView(glm::vec3 target)
{
    direction = glm::normalize(target - position);
   // distance = glm::length(direction);
    right = glm::normalize(glm::cross(direction,glm::vec3(0.0f,1.0f,0.0f)));
    up = glm::cross(right, direction);
    view = glm::lookAt(position, position + direction, up);
}