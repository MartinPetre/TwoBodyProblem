#pragma once
#include <glm/glm.hpp>

#include "project/types.h"

struct GLFWwindow;

class Camera
{
    public:
        glm::dvec3 position;
        glm::dvec3 target;
        glm::dvec3 direction;
        glm::dvec3 right;
        glm::dvec3 up;
        glm::dmat4 view;
        glm::dvec3 origin;
        Follow follow;
        double pitch;
        double yaw;
        
        double distance;

        Camera(glm::dvec3 p, glm::dvec3 t);
        void update_view();
        void update_camera();
        void reset_camera();
        void move_camera_w_input(GLFWwindow *window, glm::dvec3 planet_pos, glm::dvec3 star_pos);
};

