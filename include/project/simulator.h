#pragma once

#include <glm/glm.hpp>
#include <string>
#include "project/orbit.h"

struct State {
    glm::dvec3 p, v;

    State operator+(const State& s) const {
        return {p + s.p, v + s.v};
    }

    State operator*(double a) const {
        return {p * a, v * a};
    }

    State operator/(double a) const {
        return {p / a, v / a};
    }
};

enum class Solver {
    RK4,
    EF,
    SE
};

class Simulator
{
    public:
        double h;
        Solver solver; // Default RK4
        std::string solver_name;

        State step(State state);
        State rk4(State (*f)(State), State state);
        State euler_forward(State (*f)(State), State state);
        State symplectic_euler(State (*f)(State), State state);

        void set_solver(const std::string &solver_choice, double dt);
};

State relative_dynamics(State state);