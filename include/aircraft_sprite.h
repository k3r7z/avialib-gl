#ifndef AIRCRAFT_SPRITE_H
#define AIRCRAFT_SPRITE_H
#include "aircraft.h"
#include <glad/gl.h>
#include <GLFW/glfw3.h>


class AircraftSprite { 

 public:
    AircraftSprite();
    ~AircraftSprite();
    AircraftSprite(const AircraftSprite&) = delete;
    AircraftSprite& operator=(const AircraftSprite&) = delete;
    void draw(GLFWwindow* window, const avialib::Aircraft& aircrfaft);

 private:
    const char* texture_path = "../resources/images/aircraft.png";
    const char* vert_shader_path = "../resources/shaders/aircraft.vert";
    const char* frag_shader_path = "../resources/shaders/aircraft.frag";
    GLuint texture_id = 0;
    GLuint vao_id = 0;
    GLuint vbo_id = 0;
    GLuint vert_shader_id = 0;
    GLuint frag_shader_id = 0;
    GLuint shader_id = 0;

    int load_texture();
    int init_vertex();
    int init_shaders();
};

#endif
