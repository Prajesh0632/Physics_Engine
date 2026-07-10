# Physics Engine

A real-time 3D physics engine and interactive sandbox written in modern C++ with
OpenGL 3.3. Spawn shapes (spheres, cuboids, rectangles), watch them fall, collide,
and settle under a custom rigidbody simulation, and drive the whole scene through
an in-app UI with a free-look camera and GPU text rendering.

<!-- Add a screenshot or GIF here once you have one:
![screenshot](docs/screenshot.png) -->

## Features

- **Custom rigidbody physics** — gravity, friction, restitution, and mass derived
  from per-shape density
- **Collision detection & resolution** for sphere–sphere, sphere–floor,
  sphere–wall, sphere–cuboid, cuboid–cuboid, cuboid–floor, and cuboid–wall pairs
- **2D and 3D shapes** — spheres, cuboids, and rectangles, plus a ground floor
- **Interactive UI system** — buttons, dialog boxes, and text boxes to spawn and
  configure objects at runtime
- **Free-look camera** with WASD movement and arrow-key look
- **GPU text rendering** via FreeType (glyph atlas)
- **Modular subsystem architecture** — the engine composes independent `World`
  and `Ui` systems, each split into focused subsystems

## Controls

| Input          | Action                     |
|----------------|----------------------------|
| `W` / `S`      | Move camera forward / back |
| `A` / `D`      | Strafe camera left / right |
| Arrow keys     | Look (pitch / yaw)         |
| Mouse + UI     | Spawn and configure shapes |
| `Esc`          | Quit                       |

## Architecture

The entry point (`main.cpp`) creates a GLFW window, loads OpenGL via GLAD, and
hands control to a single `Engine`. The engine owns two top-level systems and
ticks them every frame with a delta time:

```
Engine
├── World   → world_handler → floor / sphere / cuboid subsystems → Physics
└── Ui      → ui_handler    → button / dialogbox / textbox subsystems
```

| Directory          | Purpose                                                      |
|--------------------|--------------------------------------------------------------|
| `engine/`          | Core `Engine` that composes and runs the World and UI        |
| `world/`           | World state and per-shape subsystems (floor, sphere, cuboid) |
| `Physics/`         | Rigidbody integration, collision detection and resolution    |
| `resources/`       | Shape geometry and scene/resource management                 |
| `resources/shapes/`| 2D (`rectangle`) and 3D (`sphere`, `cuboid`) mesh generation |
| `shaders/`         | GLSL shader source (as headers) and shader-program creation  |
| `camera/`          | Camera math and keyboard/mouse input processing              |
| `ui/`              | UI components and subsystems (buttons, dialogs, text boxes)  |
| `text/`            | FreeType-based glyph atlas and text renderer                 |
| `transformations/` | Projection and transform helpers                             |
| `utils/`           | Shared structs (rigidbody, vertex, translation) and constants|

### Physics constants

Simulation tuning lives in `utils/physics_constant.hpp`:

| Constant                     | Value | Meaning                          |
|------------------------------|-------|----------------------------------|
| `g`                          | 9.8   | Gravitational acceleration       |
| `sphere_density`             | 0.5   | Sphere density (→ mass)          |
| `cuboid_density`             | 1.0   | Cuboid density (→ mass)          |
| `sphere_restitution`         | 0.4   | Sphere bounciness                |
| `cuboid_restitution`         | 0.1   | Cuboid bounciness                |
| `floor_friction_coefficient` | 0.1   | Ground friction                  |
| `floor_height`               | -1.0  | World-space floor plane          |

## Requirements

- A C++ compiler with C++17 support (tested with **MinGW-w64 `g++`** on Windows)
- [GLFW 3.4](https://www.glfw.org/) — windowing and input
- [GLAD](https://glad.dav1d.de/) — OpenGL 3.3 core loader (`gl.c` is compiled in)
- [GLM](https://github.com/g-truc/glm) — header-only math library
- [FreeType 2.14.2](https://freetype.org/) — text rendering
- OpenGL 3.3-capable GPU/driver

## Building

`build.bat` compiles every source file in one `g++` invocation. Its own project
paths are resolved relative to the script, so you can clone anywhere. The
**external dependency** paths default to a local layout but can be overridden
with environment variables:

| Variable        | Default                                                 |
|-----------------|---------------------------------------------------------|
| `GLFW_DIR`      | `D:/OPENGL-Projects/glfw-3.4.bin.WIN64`                  |
| `GLAD_DIR`      | `D:/OPENGL-Projects/glad/glad`                          |
| `GLM_DIR`       | `D:/OPENGL-Projects/glm/glm`                            |
| `FREETYPE_DIR`  | `D:/OPENGL-Projects/freetype-2.14.2/freetype-2.14.2`    |

To build with your own dependency locations:

```bat
set GLFW_DIR=C:/libs/glfw-3.4.bin.WIN64
set GLAD_DIR=C:/libs/glad
set GLM_DIR=C:/libs/glm
set FREETYPE_DIR=C:/libs/freetype-2.14.2
build.bat
```

`GLAD_DIR` is expected to contain `include/` and `src/gl.c`; `FREETYPE_DIR` is
expected to contain `include/` and `objs/.libs`. A successful build produces
`main.exe` in the project root.

## Running

```bat
main.exe
```

The bundled `glfw3.dll` and `glew32.dll` must sit next to the executable at
runtime (they are included in this repository).

## Project layout notes

- Shaders are stored as C++ header strings under `shaders/lists/` and compiled
  into programs by `shaders/create/generate.cpp`.
- Build artifacts (`main.exe`, object files) are git-ignored; the runtime DLLs
  are intentionally committed so the project runs immediately after cloning.

## License

No license has been specified yet. Add a `LICENSE` file if you intend others to
reuse this code.
