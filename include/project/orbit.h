#pragma once

#include "project/general.h"

class Orbit
{
    public:
        // Astrodynamics
        double nu, nu_dot;
        double r, p, v, phi;
        double dt;
        double ecc;
        double h, E;
        double a, b;
        Cartesian c_coords, c_coords_1, c_coords_2;
        Polar p_coords;

        Orbit();
        void step_astrodynamics();
        Cartesian glmvec3_to_cartesian_absolute_pos_1(glm::dvec3 pos);
        Cartesian glmvec3_to_cartesian_absolute_pos_2(glm::dvec3 pos);
};

const double G {1}; //Gravitational constant in canonical units [DU^3/(TU*Msun)]
const double M{1};
const double m{0.3};
const double mu{G*(M+m)};