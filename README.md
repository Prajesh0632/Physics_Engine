# Physics Engine

A real-time 3D physics engine and sandbox built in C++ with OpenGL. Spawn shapes
(spheres, cuboids, rectangles), watch them interact under simulated physics, and
control the scene through an in-app UI with camera navigation and text rendering.

## Features

- Real-time rigidbody physics simulation
- 2D and 3D shape spawning (spheres, cuboids, rectangles, floor)
- Interactive UI system (buttons, dialog boxes, text boxes)
- Free-look camera with keyboard/mouse input
- GPU text rendering via FreeType
- Modular subsystem architecture (world, engine, resources, shaders)

## Requirements

- A C++ compiler (MinGW-w64 `g++` on Windows)
- [GLFW 3.4](https://www.glfw.org/) (windowing/input)
- [GLAD](https://glad.dav1d.de/) (OpenGL loader)
- [GLM](https://github.com/g-truc/glm) (math)
- [FreeType 2.14.2](https://freetype.org/) (text rendering)

## Building

The build paths in `build.bat` currently point to local install locations, e.g.:

```bat
set GLFW_DIR=D:/OPENGL-Projects/glfw-3.4.bin.WIN64
set GLAD_DIR=D:/OPENGL-Projects/glad/glad
set GLM_DIR=D:/OPENGL-Projects/glm/glm
set FREETYPE_DIR=D:/OPENGL-Projects/freetype-2.14.2/freetype-2.14.2
```

Update those variables to match where you installed the dependencies, then run:

```bat
build.bat
```

On success this produces `main.exe`. The bundled `glfw3.dll` and `glew32.dll`
must be alongside the executable at runtime.

## Running

```bat
main.exe
```

## Project structure

| Directory          | Purpose                                             |
|--------------------|-----------------------------------------------------|
| `engine/`          | Core engine loop                                    |
| `world/`           | World state and subsystems (floor, sphere, cuboid)  |
| `Physics/`         | Physics simulation and integration                  |
| `resources/`       | Shape definitions and scene management              |
| `shaders/`         | Shader creation and lists                           |
| `camera/`          | Camera and input handling                           |
| `ui/`              | UI components and subsystems                         |
| `text/`            | FreeType-based text rendering                        |
| `transformations/` | Projection and transform helpers                    |
| `utils/`           | Structs and helper utilities                         |
