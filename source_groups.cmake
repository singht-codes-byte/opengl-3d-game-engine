set(PROJECT_SOURCES
    src/main.cpp

    src/SDLDisplay.cpp
    src/Mesh.cpp
    src/Shader.cpp
    src/Texture.cpp
    src/obj_loader.cpp
    src/Text.cpp
    src/Helpers.cpp
    src/Camera.cpp
    src/ShadowManager.cpp
    src/GameShader.cpp
    src/Scene.cpp
    src/Scene2d.cpp
    src/Cube.cpp
    src/Car.cpp
    src/Skybox.cpp
    src/Path.cpp
)
source_group("Source Files"    FILES        ${PROJECT_SOURCES})

set(PROJECT_HEADERS
    src/SDLDisplay.h
    src/Mesh.h
    src/Shader.h
    src/Texture.h
    src/Transform.h
    src/Camera.h
    src/obj_loader.h
    src/IUserInterface.h
    src/Text.h
    src/Helpers.h
    src/FPS.h
    src/ShadowManager.h
    src/GameShader.h
    src/Scene.h
    src/Scene2d.h
    src/Cube.h
    src/Car.h
    src/Skybox.h
    src/Path.h
    src/Light.h
)
source_group("Header Files"    FILES        ${PROJECT_HEADERS})

set(RESOURCE_FILES
    assets/shaders/fshader1.txt
    assets/shaders/vshader1.txt
    assets/shaders/textfshader.txt
    assets/shaders/textvshader.txt
    assets/shaders/depthfshader.txt
    assets/shaders/depthvshader.txt
    assets/shaders/debug_shadowfshader.txt
    assets/shaders/debug_shadowvshader.txt
    assets/shaders/basicfshader.txt
    assets/shaders/basicvshader.txt
    assets/shaders/skyboxfshader.txt
    assets/shaders/skyboxvshader.txt
)
source_group("Resource Files" FILES ${RESOURCE_FILES})
