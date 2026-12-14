cmake_minimum_required(VERSION 3.20)
project(test LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(IMGUI REQUIRED IMPORTED_TARGET imgui)

add_library(glad STATIC third_party/glad/src/gl.c)

target_include_directories(glad PUBLIC third_party/glad/include)

add_executable(test
  src/main.cpp
  src/aircraft_sprite.cpp
  src/shaders.cpp
)


target_include_directories(test PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/../avialib/include
)

target_link_directories(test PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/../avialib/build
)


target_compile_options(test PRIVATE -Wall -Wextra)

target_link_libraries(test PRIVATE
  avialib
  glm::glm
  PkgConfig::IMGUI
  glad
  glfw
  OpenGL::GL
)
