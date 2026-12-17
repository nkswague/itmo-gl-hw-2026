cmake_minimum_required(VERSION 3.16)
project(itmo-gl-hw-2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(BUILD_SHARED_LIBS OFF)
set(TINYGLTF_HEADER_ONLY OFF CACHE BOOL "Use TinyGLTF as a header-only library")
set(TINYGLTF_BUILD_LOADER_EXAMPLE OFF CACHE BOOL "Build the TinyGLTF command-line example")
set(TINYGLTF_INSTALL OFF CACHE BOOL "Install TinyGLTF")

FetchContent_Declare(
    tinygltf
    GIT_REPOSITORY https://github.com/syoyo/tinygltf.git
    GIT_TAG 488a70a3df62a4df1a736e9e56fb8836580c4888
)

FetchContent_MakeAvailable(tinygltf)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets OpenGLWidgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets OpenGLWidgets)

set(APP_SOURCES
    src/main.cpp
    src/camera/camera.cpp
    src/camera/mouse.cpp
    src/floor/floor.cpp
    src/io/glb.cpp
    src/light/lamp.cpp
    src/light/light_dialog.cpp
    src/light/light_uniforms.cpp
    src/light/lights.cpp
    src/light/shadow_map.cpp
    src/morph/geometry.cpp
    src/morph/morph.cpp
    src/morph/slider.cpp
    src/morph/stone_texture.cpp
    src/render/renderer.cpp
    src/scene/scene.cpp
    src/ui/fps.cpp
    src/ui/gl_widget.cpp
    src/ui/view.cpp
    src/ui/window.cpp
)

set(APP_HEADERS
    src/camera/camera.h
    src/camera/mouse.h
    src/floor/floor.h
    src/io/glb.h
    src/light/lamp.h
    src/light/light_dialog.h
    src/light/light_uniforms.h
    src/light/lights.h
    src/light/shadow_map.h
    src/mesh/mesh.h
    src/morph/geometry.h
    src/morph/morph.h
    src/morph/slider.h
    src/morph/stone_texture.h
    src/render/renderer.h
    src/scene/scene.h
    src/ui/fps.h
    src/ui/gl_widget.h
    src/ui/view.h
    src/ui/window.h
)

add_executable(itmo-gl-hw-2026
    ${APP_SOURCES}
    ${APP_HEADERS}
    assets/resources.qrc
    assets/shaders/floor.glsl
    assets/shaders/lamp.frag
    assets/shaders/lamp.vert
    assets/shaders/mesh.vert
    assets/shaders/mesh.frag
    assets/shaders/phong.glsl
    assets/shaders/shadow.frag
    assets/shaders/shadow.glsl
    assets/shaders/stone.glsl
)

list(TRANSFORM APP_HEADERS PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/" OUTPUT_VARIABLE HEADER_PATHS)
set_property(SOURCE ${APP_SOURCES} APPEND PROPERTY OBJECT_DEPENDS ${HEADER_PATHS})

target_include_directories(itmo-gl-hw-2026 PRIVATE src)

target_link_libraries(itmo-gl-hw-2026 PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::OpenGLWidgets
    tinygltf
)
