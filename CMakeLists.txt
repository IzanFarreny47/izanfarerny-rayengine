cmake_minimum_required(VERSION 3.10)

project(PathTracing VERSION 1.0 LANGUAGES CXX)

# Configuració de C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add a compiler flag
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -fPIC")

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Path to the resources folder
set(RESOURCES_DIR "${CMAKE_SOURCE_DIR}/resources")

cmake_policy(SET CMP0100 NEW)

# Afegir fitxers del projecte
# Afegir els fitxers font
file(GLOB SOURCES
    "src/*.cpp"
    "src/Scene/*.cpp"
    "src/Scene/GeometricObjects/*.cpp"
    "src/Scene/Lights/*.cpp"
    "src/Scene/Materials/*.cpp"
    "src/Scene/Shaders/*.cpp"
    "src/Resources/*.cpp"
    "src/Renders/*.cpp"
    "src/Renders/Integrators/*.cpp"
    "src/Utilities/*.cpp"

    "src/*.hpp"
    "src/Scene/*.hpp"
    "src/Scene/GeometricObjects/*.hpp"
    "src/Renders/*.hpp"
    "src/Renders/Integrators/*.hpp"
    "src/Scene/Lights/*.hpp"
    "src/Scene/Materials/*.hpp"
    "src/Resources/*.hpp"
    "src/Scene/Shaders/*.hpp"
    "src/Utilities/*.hpp"
    "src/Utilities/TGs/*.hpp"

    "external/imgui/*.cpp"                           # Fitxers principals de Dear ImGui
    "external/imgui/backends/imgui_impl_glfw.cpp"    # Backend GLFW
    "external/imgui/backends/imgui_impl_opengl3.cpp" # Backend OpenGL
    "external/ImGuiFileDialog/ImGuiFileDialog.cpp"   # File Dialog
    "external/ImGuiFileDialog/stb/*.cpp"             # File Dialog

)

# Find Packages
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)

find_package(nlohmann_json 3.11.3 REQUIRED)

find_package(PkgConfig REQUIRED)

# Find the GLFW package
pkg_search_module(GLFW REQUIRED glfw3)

# Paths per a Homebrew (macOS)
if(APPLE)
    execute_process(COMMAND brew --prefix glew OUTPUT_VARIABLE GLEW_PREFIX OUTPUT_STRIP_TRAILING_WHITESPACE)

    #set(GLEW_INCLUDE_DIR /opt/homebrew/include)
    #set(GLEW_LIBRARY /opt/homebrew/lib/libGLEW.a)
    set(GLEW_INCLUDE_DIR ${GLEW_PREFIX}/include)
    set(GLEW_LIBRARY ${GLEW_PREFIX}/lib/libGLEW.a)
    set(GLEW_LIBRARY GLEW::GLEW)
endif()

# Llibreries externes
include_directories(
    src
    src/Scene
    src/Scene/Lights
    src/Scene/GeometricObjects
    src/Scene/Materials
    src/Scene/Shaders
    src/Renders
    src/Renders/Integrators
    src/Utilities
    src/Utilities/TGs
    src/Resources
    
    external
    external/imgui
    external/ImGuiFileDialog
    external/glm
    external/ImGuifileDialog/stb

    /usr/local/include/

)

# Crear executable
add_executable(TracerToy ${SOURCES})

target_link_libraries(TracerToy
    ${GLEW_LIBRARY}
    ${GLFW_LIBRARIES}
    ${OPENGL_LIBRARIES}
    nlohmann_json::nlohmann_json
)

# Inject the RESOURCES_DIR constant into the executable
target_compile_definitions(TracerToy PUBLIC
    RESOURCES_DIR="${RESOURCES_DIR}"
)
