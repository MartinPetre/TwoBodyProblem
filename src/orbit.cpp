#include "project/orbit.h"
#include <algorithm>
#include <iostream>

void Orbit::step_astrodynamics() {
    // Astrodynamics
    nu = nu + dt*nu_dot;
    r = p/(1+ecc*cos(nu));
    v = sqrt(2*(E+mu/r));
    phi = acos(std::clamp(h/(r*v), -1.0, 1.0));
    nu_dot = v*cos(phi)/r;
    p_coords = {nu, r};
    c_coords = polar_to_cartesian(&p_coords);
    c_coords_1 = {-m/(m+M)*c_coords.x, -m/(m+M)*c_coords.y};
    c_coords_2 = {M/(m+M)*c_coords.x, M/(m+M)*c_coords.y};
}

Orbit::Orbit() {
    // Initial condition of relative dynamics
    r = 2.5; // initial relative distance [DU]
    phi = 0.3; // intial flight-path angle [rad]
    v = 0.8; // inital relative speed [1 DU/TU]
    
    nu_dot = v*cos(phi)/r;
    dt = 0.1; // TU
    h = r*v*cos(phi); // specific angular momentum
    p = h*h/mu;
    E = v*v/2 - mu/r;
    ecc =sqrt(1+2*E*h*h/(mu*mu));
    nu = calculate_polar_angle(p, r, ecc);

    a = -mu/(2.0*E);           // Semi-major axis
    b = a*sqrt(1.0-ecc*ecc);   // Semi-minor axis

    std::cout << "Eccentricity of orbit: " << ecc <<'\n';
    
    p_coords = {nu, r};
    c_coords = polar_to_cartesian(&p_coords);
    c_coords_1 = {-m/(m+M)*c_coords.x, -m/(m+M)*c_coords.y};
    c_coords_2 = {M/(m+M)*c_coords.x, M/(m+M)*c_coords.y};
}

Cartesian Orbit::glmvec3_to_cartesian_absolute_pos_1(glm::dvec3 pos) {
    return {-m/(m+M)*pos.x, -m/(m+M)*pos.z};
}

Cartesian Orbit::glmvec3_to_cartesian_absolute_pos_2(glm::dvec3 pos) {
    return {M/(m+M)*pos.x, M/(m+M)*pos.z};
}