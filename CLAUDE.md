# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a C++ OpenGL graphics project built with Visual Studio 2019 using FreeGLUT. The project implements a simple 2D game engine with texture rendering, sprite support, and basic game object management.

## Build System

**Visual Studio Solution:** `OpenGL.sln`
**Project:** `ConsoleApplication1/ConsoleApplication1.vcxproj`
**Platform Toolset:** v143 (Visual Studio 2022)

### Building the Project

The project is configured for Windows with Visual Studio. To build:

```bash
# Open in Visual Studio
# Build -> Build Solution (or Ctrl+Shift+B)
```

**Supported Configurations:**
- Debug|Win32
- Release|Win32
- Debug|x64
- Release|x64

### Dependencies

The project uses vendored libraries in `ConsoleApplication1/include/`:
- **FreeGLUT** (`include/freeglut/`) - OpenGL windowing and input
- **GLEW** (referenced in project settings) - OpenGL extension loading
- **stb_image.h** - Image loading for textures

**Important:** The project file contains hardcoded absolute paths (e.g., `D:\Users\Brandon Edmonds\...`). These paths are system-specific and may need adjustment when working on different machines.

## Architecture

### Core Game Loop

The application follows a traditional OpenGL/GLUT game loop architecture:

1. **Initialization** (`init()` in main.cpp:42-51)
   - Sets up orthographic projection with `gluOrtho2D()`
   - Initializes the `Game` instance
   - Configures depth testing

2. **Update Loop** (`display()` in main.cpp:27-40)
   - Clears buffers
   - Enables texture mapping
   - Calls `Game.Update()` which handles both update and rendering
   - Posts redisplay for continuous rendering

3. **Input Handling** (`keyboard()` in main.cpp:16-19)
   - Delegates to `Game.Input()`
   - ESC key (keycode 27) exits the application

### Class Hierarchy

**Game** (Game.h:6-83)
- Core game manager that owns textures and handles rendering
- Manages screen boundaries (500x500 logical units)
- Renders a background texture and a rotating foreground sprite
- The foreground uses alpha blending for transparency

**GameObject** (GameObject.h:5-21)
- Base class for renderable game entities
- Contains position (`Vec3`) and sprite texture
- Provides virtual `draw()` method for texture binding

**Ball** (Ball.h:5-12)
- Inherits from `GameObject`
- Circle-drawing game object (currently minimal implementation)

**Texture** (Texture.h:7-64)
- Wraps OpenGL texture operations
- Uses stb_image for loading PNG/JPG files
- Handles texture generation, binding, and cleanup
- **Important:** Constructor takes `std::string&&` (rvalue reference) for file path
- Supports alpha channels (RGBA) for transparency

**Mesh** (Mesh.h:36-63)
- Represents 3D polygon mesh data loaded from text files
- Reads vertex positions, normals, and face indices
- Provides OpenGL rendering via `drawMesh()`
- File format: custom text format parsed by `readFile()`

**Vec3** (Vec3.h:2-30)
- Simple 3D vector class with x, y, z components
- Provides `Zero()` static factory method
- Immutable getters (const methods)

### Texture System

Textures are loaded from `include/resources/png/`:
- Background: `red-space.png`
- Foreground: `sharingan2-edit.png` (with alpha transparency)

**Texture Loading Process:**
1. `stbi_set_flip_vertically_on_load(1)` - Flip for OpenGL coordinates
2. Load with 4 channels forced (RGBA) for alpha support
3. Generate OpenGL texture ID with `glGenTextures()`
4. Upload to GPU with `glTexImage2D()` and mipmaps via `gluBuild2DMipmaps()`

**Alpha Blending Setup** (Game.h:58-61):
```cpp
glEnable(GL_BLEND);
glEnable(GL_ALPHA_TEST);
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
```

### Coordinate System

- **Logical coordinates:** (-250, -250) to (250, 250) via `gluOrtho2D(-SCREEN_WIDTH/2, SCREEN_WIDTH/2, ...)`
- **Window size:** 1420x1420 pixels (defined in main.cpp:7)
- **Rendering mode:** Single-buffered (`GLUT_SINGLE`) with depth and RGBA

### Current Implementation Notes

- The project uses single buffering instead of double buffering (may cause flicker)
- Rotation is implemented as incremental updates per frame (Game.h:54)
- Several class implementations are minimal (e.g., `Game.cpp`, `GameObject.cpp` contain placeholder implementations)
- The `GameTime` class exists but is not actively used in the current game loop

## File Organization

```
ConsoleApplication1/
├── main.cpp              - Entry point, GLUT initialization, game loop
├── Game.h/cpp            - Main game manager
├── GameObject.h/cpp      - Base renderable entity
├── Ball.h/cpp            - Circle game object
├── Texture.h/cpp         - Texture loading and management
├── Mesh.h/mesh.cpp       - 3D mesh loading and rendering
├── Vec3.h/cpp            - 3D vector math
├── GameTime.h/cpp        - Time utilities (unused)
├── stb_image.h           - Image loading library (header-only)
├── stb_imagee.cpp        - stb_image implementation file
└── include/
    ├── freeglut/         - FreeGLUT library
    └── resources/png/    - Texture assets
```

## Common Patterns

### Creating a New Texture
```cpp
Texture myTexture("include/resources/png/my-image.png");
myTexture.GenerateTexture();  // Call in init
myTexture.Bind();             // Call before drawing
```

### Adding a New GameObject
1. Inherit from `GameObject`
2. Override `draw()` if custom rendering needed
3. Use `position` (Vec3) for positioning

### Mesh Loading
Meshes use a custom text format parsed by `Mesh::readFile()`:
- Line 1: `numVerts numNormals numFaces`
- Next numVerts lines: vertex positions (x y z)
- Next numNormals lines: normal vectors (x y z)
- For each face: nVerts, followed by vertex indices, then normal indices
