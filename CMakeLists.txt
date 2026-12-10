cmake_minimum_required(VERSION 3.23)
project(leek3D)

include_directories(${CMAKE_SOURCE_DIR}/include)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

add_executable(leek3D)

target_sources(leek3D
  PRIVATE 
    src/stb_image.cpp
    src/glad.c
    
    src/main.cpp
    src/window.cpp
    src/camera.cpp
    src/material.cpp
    src/mesh.cpp
    src/model.cpp
    src/actor.cpp
    src/skybox.cpp
    src/light.cpp
    src/directional_light.cpp
    src/point_light.cpp
    src/scene.cpp

    src/collider.cpp
    src/collider_plane.cpp
    src/collider_sphere.cpp
    src/physics_engine.cpp

    # src/particle_emitter.cpp
)

target_link_libraries(leek3D glfw OpenGL::GL glm::glm assimp::assimp)
