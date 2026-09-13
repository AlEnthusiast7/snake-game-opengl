# Snake Game

A classic Snake game built from scratch in **C++ and OpenGL**, featuring real-time rendering, keyboard-controlled movement, collision detection, scoring, and a custom graphics pipeline.

## Overview

This project was developed to explore **C++ game development and real-time computer graphics**, with a focus on understanding how rendering, game logic, input handling, and program structure work together.

The game uses **OpenGL** for rendering and **CMake** for project configuration and build management.

## Technologies

* **C++**
* **OpenGL**
* **GLSL**
* **CMake**
* **GLFW**
* **GLAD**

## Project Structure

```text
snake-game-opengl/
├── src/              # Game source code
├── lib/              # External libraries
├── shaders/          # Vertex and fragment shaders
├── assets/           # Game assets
├── CMakeLists.txt    # CMake build configuration
└── README.md
```

## How It Works

The game runs through a continuous update and rendering loop:

1. Process keyboard input from the player.
2. Update the Snake's position based on its current direction.
3. Check for collisions with food, the game boundaries, and the Snake itself.
4. Update the Snake and score when food is collected.
5. Render the updated game state using OpenGL.
6. Repeat each frame to produce real-time gameplay.

## Graphics

The game uses an OpenGL rendering pipeline with custom GLSL shaders.

The rendering process involves sending geometry and transformation data to the GPU, where the vertex and fragment shaders process the geometry before producing the final image displayed on screen.

This provided practical experience with:

* Vertex buffers
* Vertex attributes
* Shader programs
* GPU-based rendering
* Coordinate transformations
* The OpenGL rendering pipeline

## Building

### Requirements

Make sure the following are installed:

* A C++ compiler supporting C++11 or later
* CMake
* OpenGL
* GLFW
* GLAD

### Build

Clone the repository:

```bash
git clone https://github.com/mo-b1/snake-game-opengl.git
cd snake-game-opengl
```

Create a build directory:

```bash
mkdir build
cd build
```

Configure and build the project:

```bash
cmake ..
cmake --build .
```

Run the generated executable.

> The exact executable name and build command may vary depending on the platform and CMake configuration.

## What I Learned

This project strengthened my understanding of **C++ application structure, object-oriented programming, real-time game loops, collision detection, and computer graphics**.

It also gave me practical experience working with a C++ build system and integrating external libraries into a larger project.

## Future Improvements

Potential improvements include:

* Adding multiple difficulty levels
* Introducing animations and visual effects
* Adding persistent high scores
* Improving graphical assets
* Adding sound effects and background music
* Implementing additional game modes
