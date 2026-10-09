
cmake_minimum_required(VERSION 3.25)

project(OPENGL3DGAMEENGINE
    VERSION 1.0
    LANGUAGES CXX
)

# Project root
set(PROJECT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

# Source and header files
include("${PROJECT_ROOT}/source_groups.cmake")

# Create executable
add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

# Header search paths
target_include_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_ROOT}/src"
    "${PROJECT_ROOT}/libs/freetype-2.9.1/include"
    "${PROJECT_ROOT}/libs/SDL2-devel-2.0.8-VC/SDL2-2.0.8/include"
    "${PROJECT_ROOT}/libs/glm-0.9.9-a1"
    "${PROJECT_ROOT}/libs/glew-2.1.0/include"
)

# Detect architecture automatically
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(FT_ARCH_DIR "win64")
    set(GLEW_ARCH_DIR "x64")
    set(SDL2_ARCH_DIR "x64")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(FT_ARCH_DIR "win32")
    set(GLEW_ARCH_DIR "Win32")
    set(SDL2_ARCH_DIR "x86")
else()
    message(FATAL_ERROR "Unsupported target architecture")
endif()

message(STATUS "Target architecture: ${CMAKE_SIZEOF_VOID_P}-byte")
message(STATUS "FreeType architecture directory: ${FT_ARCH_DIR}")
message(STATUS "GLEW architecture directory: ${GLEW_ARCH_DIR}")
message(STATUS "SDL2 architecture directory: ${SDL2_ARCH_DIR}")

# Library directories
target_link_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_ROOT}/libs/freetype-2.9.1/${FT_ARCH_DIR}"
    "${PROJECT_ROOT}/libs/SDL2-devel-2.0.8-VC/SDL2-2.0.8/lib/${SDL2_ARCH_DIR}"
    "${PROJECT_ROOT}/libs/glew-2.1.0/lib/Release/${GLEW_ARCH_DIR}"
)

# Linker dependencies
# Assumes dynamic GLEW linking.
target_link_libraries(${PROJECT_NAME} PRIVATE
    freetype
    glew32
    glew32s
    SDL2
    SDL2main
    SDL2test
    opengl32
)

# Set Visual Studio debugger working directory
set_property(TARGET ${PROJECT_NAME}
    PROPERTY VS_DEBUGGER_WORKING_DIRECTORY
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)

# ------------------------------------------
# INSTALL SECTION
# ------------------------------------------

# Install executable beside runtime assets
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION .
)

# Collect runtime DLLs for the selected architecture
file(GLOB RUNTIME_DLLS CONFIGURE_DEPENDS
    "${PROJECT_ROOT}/libs/freetype-2.9.1/${FT_ARCH_DIR}/*.dll"
    "${PROJECT_ROOT}/libs/SDL2-devel-2.0.8-VC/SDL2-2.0.8/lib/${SDL2_ARCH_DIR}/*.dll"
    "${PROJECT_ROOT}/libs/glew-2.1.0/bin/Release/${GLEW_ARCH_DIR}/*.dll"
)

if(RUNTIME_DLLS)
    install(FILES ${RUNTIME_DLLS}
        DESTINATION .
    )
endif()

# Collect every file under assets, including nested shader files.
# Flatten all files into the executable directory.
file(GLOB_RECURSE ASSET_FILES
    CONFIGURE_DEPENDS
    LIST_DIRECTORIES false
    "${PROJECT_ROOT}/assets/*"
)

if(ASSET_FILES)
    install(FILES ${ASSET_FILES}
        DESTINATION .
    )
endif()

# Automatically install after a successful build.
# The installation prefix is the executable's actual output directory.
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND "${CMAKE_COMMAND}"
        --install "${CMAKE_BINARY_DIR}"
        --config "$<CONFIG>"
        --prefix "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    COMMENT "Installing ${PROJECT_NAME}, DLLs, and flattened assets..."
    VERBATIM
)
