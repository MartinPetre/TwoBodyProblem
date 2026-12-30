#include "project/simulator.h"
#include "project/init.h"
#include "project/orbit.h"

void Simulator::set_solver(const std::string &solver_choice, double dt) {
    h = dt;
    if (solver_choice == "RK4") {
        solver = Solver::RK4;
        solver_name = "Fourth-order Runge-Kutta";
    }
    else if (solver_choice == "EF") {
        solver = Solver::EF;
        solver_name = "Euler Forward";
    }
    else if (solver_choice == "SE") {
        solver = Solver::SE;
        solver_name = "Symplectic Euler";
    }
}

State Simulator::step(State state) {
    switch (solver) {
        case (Solver::RK4):
            return rk4(relative_dynamics, state);
        case (Solver::EF):
            return euler_forward(relative_dynamics, state);
        case (Solver::SE):
            return symplectic_euler(relative_dynamics, state);
        default:
            throw std::invalid_argument("Unknown solver");
    }
}

State Simulator::rk4(State (*f)(State), State state) {

    State k1 = f(state);
    State k2 = f(state + k1*h*0.5);
    State k3 = f(state + k2*h*0.5);
    State k4 = f(state + k3*h);

    return (state + (k1 + k2*2.0 + k3*2.0 + k4)*h/6.0);
}

State Simulator::euler_forward(State (*f)(State), State state) {
    return state + f(state)*h;
}

State Simulator::symplectic_euler(State (*f)(State), State state) {
    State next;
    next.v = state.v + f(state).v*h;
    next.p = state.p + next.v*h;
    return next;
}

State relative_dynamics(State state) {
    State xdot;

    double r = glm::length(state.p);
    xdot.p = state.v;
    xdot.v = state.p*(-G*(M+m)/(r*r*r));

    return xdot;
}