# opengl-3d-game-engine
Minimal attempt to build a game engine from scratch in C++ and OpenGL.

## Core Infrastructure
Before you can render a single triangle, you need a solid foundation to handle the application's lifecycle and system events.
- **Windowing & Input Management:** Instead of writing platform-specific code for Windows or Linux, engines use libraries like **GLFW** or **SDL2**. This subsystem captures keyboard, mouse, or controller inputs and dispatches them to the rest of the engine.
- **The Game Loop:** The heartbeat of your engine. It needs a high-resolution timer to compute the `deltaTime` (the time taken to render the previous frame). This ensures gameplay speed remains constant regardless of whether the game is running at 30 FPS or 300 FPS.
- Button Inputs, Mouse Click

## Rendering Subsystem (OpenGL)
We don't want raw OpenGL calls (`glDrawArrays`, `glBindTexture`) scattered all over your gameplay code.
- **Resource Management:** A system to load, cache, and manage assets like textures, fonts, and 3D meshes (usually using a library like **Assimp** to parse formats like `.obj` or `.fbx`).
- **Shader Abstraction:** A C++ wrapper class that compiles, links, and manages GLSL vertex and fragment shaders, allowing you to easily pass data (uniforms) from C++ to the GPU.
- **Camera System:** A class that manages the View and Projection matrices. It handles user perspective, field of view (FOV), and aspect ratios.
- **Material System:** A way to define _how_ an object looks (e.g., textures, specularity, colors) separate from its physical 3D shape (the mesh).
- **Shadows:** Without shadows 3d game is incomplete. We need basic shadow maps.

## Scene Management
Once you have multiple objects, you need a way to organize them in 3D space.
