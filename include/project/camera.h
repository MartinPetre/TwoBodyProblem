#pragma once

#include <glm/glm.hpp>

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
        void update_view(glm::vec3 target);
};