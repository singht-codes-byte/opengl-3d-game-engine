# opengl-3d-game-engine
Minimal attempt to build a game engine from scratch in C++ and OpenGL.

![Image](demo.png)

## Build
Using cmake:
```
cmake -S . -B build
```
For 32 bit, add `-A Win32`

## Dependencies
- Freetype - freetype-2.9.1
- GLM - glm-0.9.9-a1
- GLEW - glew-2.1.0
- SDL - SDL2-devel-2.0.8-VC

## Core Infrastructure
Before you can render a single triangle, you need a solid foundation to handle the application's lifecycle and system events.
- **Windowing & Input Management:** Instead of writing platform-specific code for Windows or Linux, engines use libraries like **SDL2**. This subsystem captures keyboard, mouse, or controller inputs and dispatches them to the rest of the engine.
- **The Game Loop:** The heartbeat of your engine. It needs a high-resolution timer to compute the `deltaTime` (the time taken to render the previous frame). This ensures gameplay speed remains constant regardless of whether the game is running at 30 FPS or 300 FPS.
- Button Inputs, Mouse Click

## Rendering Subsystem (OpenGL)
We don't want raw OpenGL calls (`glDrawArrays`, `glBindTexture`) scattered all over your gameplay code.
- **Resource Management:** A custom C++ obj_loader to load, cache, and manage assets like textures, fonts, and 3D meshes (to parse formats like `.obj`).
- **Shader Abstraction:** A C++ wrapper class that compiles, links, and manages GLSL vertex and fragment shaders, allowing you to easily pass data (uniforms) from C++ to the GPU.
- **Camera System:** A class that manages the View and Projection matrices. It handles user perspective, field of view (FOV), and aspect ratios.
- **Material System:** A way to define _how_ an object looks (e.g., textures, specularity, colors) separate from its physical 3D shape (the mesh).
- **Shadows:** Without shadows 3d game is incomplete. We need basic shadow maps.
- **Skeybox:** To show endless view of surrounding environment.

## Scene Management
Once you have multiple objects, you need a way to organize them in 3D space.
A 3D scene is a collection of one or more 3D objects.
2D scene allows rendering an overlay with text and sprite.
