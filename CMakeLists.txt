cmake_minimum_required(VERSION 3.20)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(raytracer
  src/main.cpp
  src/core/camera.cpp
  src/core/scene.cpp
  src/geometry/aabb.cpp
  src/geometry/bvh.cpp
  src/geometry/sphere.cpp
  src/geometry/triangle.cpp
  src/materials/dielectric.cpp
  src/materials/lambertian.cpp
  src/materials/metal.cpp
  src/render/renderer.cpp
  src/render/thread_pool.cpp
  src/utils/cli.cpp
  src/utils/image_writer.cpp
)

target_include_directories(raytracer
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
  SYSTEM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

target_compile_options(raytracer PRIVATE
  -Wall -Wextra -Wpedantic
  $<$<CONFIG:Release>:-O3 -march=native>
)

find_package(Threads REQUIRED)
target_link_libraries(raytracer PRIVATE Threads::Threads)