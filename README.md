![Demo](simple_orbit.gif)

# Two-Body Problem

This project visualizes the motion of two bodies due to their gravitational attraction, the so-called two-body problem. Based on the analytical solution to the two-body problem, the corresponding hyperbolic trajectories of the two bodies are generated and visualized
using the OpenGL graphics API.

The main purpose of the project was to learn the basics of OpenGL (lighting, rendering, 3D-to-2D projection, vertices, etc.). Additionally, the project provides insight into the performance of
numerical solvers compared to the analytical solution.

## Display

A display of the two bodies and their trajectory trails was created using OpenGL.

## Usage

With the program up and running, press:

-   **SPACE** for resetting the camera.
-   **W/S** - Change the pitch angle of the camera.
-   **1** - Absolute view.
-   **2** - View the relative motion of the star around the planet.
-   **3** - View the relative motion of the planet around the star.
-   **SHIFT** - Zoom in.
-   **CTRL** - Zoom out.


## Structure

-   **assets** - Contains a font for text rendering.
-   **includes** - Contains the necessary OpenGL headers and files
    (GLAD, GLFW, GLM). It also contains an **includes/shaders** folder,
    which includes the Shader class. Lastly, **includes/project**
    contains project-specific header files.
-   **src** - Contains the project C++ files and shaders.

## Build

``` bash
mkdir build
cd build
cmake ..
make
```

## Run

The default execution displays the analytical solution:

``` bash
./TwoBodyProblem
```

By adding "RK4", "SE", or "EF" as a command-line argument, both the
analytical and corresponding numerical solutions are visualized. For
example, by running the following command, the result of the Symplectic
Euler method is shown in red and the analytical solution in blue, as
seen in the GIF below.

``` bash
./TwoBodyProblem SE
```

![Demo](num_vs_analytical.gif)

## Dependencies

-   C++17 compiler
-   CMake
-   GLFW3
-   OpenGL
