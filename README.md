![Demo](simple_orbit.gif)

# Two Body Problem

This project visualizes the motion of two bodies due to their gravitational attraction to eachother, the so called two body problem. Based on the analytically solution of the two body problem the corresponding hyperbolic trajectories for the two bodies are generated and visualized using the OpenGL graphics API.

The main purpose of the project was to learn the basics of OpenGL (lighting, rendering, 3D-to-2D projection, vertices, etc.). Additionally, the project gives insight into the performance of numerical solvers in comparison to the analytical solution.

## Display
A display of the bodies and their trajectory trails was created using OpenGL.

## Usage
With the program up and running, press:
- **SPACE** for resetting the camera.
- **W/S** - Change the pitch angle of the camera.
- **1** - Absolute view
- **2** - View the relative motion of the star around the planet.
- **3** - View the relative motion of the planet around the star.

## Structure
- **assets** - Contains a font for text rendering.
- **includes** - Contains necessary OpenGL headers and files (glad, GLFW, glm). It also contains a **includes/shaders** folder which includes the Shader class. Lastly **includes/project** includes project specific header files.
- **src** - Contains project C++ files and shaders.

## Build
```bash
mkdir build
cd build
cmake ..
make
```

## Run
The default exectution shows the analytical solution:
```bash
./TwoBodyProblem
```

By adding "RK4"/"SE"/"EF" both the analytical and corresponding numerical solution is visualized. For example, by running the following command, the result of the Symplectic Euler method is shown in red and the analyical solution in blue, see the gif below.

```bash
./TwoBodyProblem SE
```

![Demo](num_vs_analytical.gif)

## Dependencies
- C++17 compiler
- CMake
- GLFW3
- OpenGL
