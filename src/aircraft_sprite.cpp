#include <bits/types/wint_t.h>
#include <cmath>
#include <glm/trigonometric.hpp>
#include <stdexcept>
#define STB_IMAGE_IMPLEMENTATION
#include "shaders.h"
#include "aircraft_sprite.h"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <cstdio>
#include <cassert>
#include "stb/stb_image.h"
#include <glm/gtc/type_ptr.hpp>


AircraftSprite::AircraftSprite()
{
    assert(load_texture() == 0);
    assert(init_vertex() == 0);
    assert(init_shaders() == 0);
}


int AircraftSprite::load_texture()
{
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(this->texture_path, &width, &height, &channels, 4);
    if(pixels == nullptr)
	return 1;

    glGenTextures(1, &this->texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    stbi_image_free(pixels);
    return 0;
}


int AircraftSprite::init_vertex()
{
    const float vertex[] = {
	-0.5f,  1.0f, 0.0f, 0.0f,
	 0.5f,  1.0f,  1.0f, 0.0f,
	 0.5f, -1.0f, 1.0f, 1.0f,

	-0.5f,  1.0f, 0.0f, 0.0f,
	-0.5f, -1.0f, 0.0f, 1.0f,
	 0.5f, -1.0f, 1.0f, 1.0f
    };

    // How much does a single pack of data weights
    constexpr GLsizei stride = 4 * sizeof(float);

    // Create Vertex Array Object
    glGenVertexArrays(1, &vao_id);

    // Create Vertex Buffer Object
    glGenBuffers(1, &vbo_id);

    // Bind created VAO
    glBindVertexArray(vao_id);

    // Bind VBO to GL_ARRAY_BUFFER
    glBindBuffer(GL_ARRAY_BUFFER, vbo_id);

    // Upload vertex data to the VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex), vertex, GL_STATIC_DRAW);

    // How to interpret first attribute: Positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(0));

    // How to interpret second attribute: Texture coordinates
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(2 * sizeof(float)));

    // Unbind VBO from GL_ARRAY_BUFFER
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // Unbind VAO
    glBindVertexArray(0);

    return 0;
}


int AircraftSprite::init_shaders()
{
    try {
	vert_shader_id = shaders::compile_shader(GL_VERTEX_SHADER, vert_shader_path);
	frag_shader_id = shaders::compile_shader(GL_FRAGMENT_SHADER, frag_shader_path);
    } catch (std::runtime_error& error) {
	glDeleteShader(frag_shader_id);
	vert_shader_id = 0;
	frag_shader_id = 0;
	std::fprintf(stderr, "Compilation error %s\n", error.what());
	return 1;
    }

    this->shader_id = glCreateProgram();
    glAttachShader(shader_id, vert_shader_id);
    glAttachShader(shader_id, frag_shader_id);
    glLinkProgram(shader_id);

    int program_status = 0;
    glGetProgramiv(shader_id, GL_LINK_STATUS, &program_status);

    if(program_status == 0){
	char log[512];
	glGetProgramInfoLog(shader_id, sizeof(log), nullptr, log);
	fprintf(stderr, "Shader link error: %s\n", log);
	glDetachShader(shader_id, vert_shader_id);
	glDetachShader(shader_id, frag_shader_id);
	glDeleteShader(vert_shader_id);
	glDeleteShader(frag_shader_id);
	glDeleteProgram(shader_id);
	vert_shader_id = 0;
	frag_shader_id = 0;
	shader_id = 0;
	return 1;
    }

    glDetachShader(shader_id, vert_shader_id);
    glDetachShader(shader_id, frag_shader_id);
    glDeleteShader(vert_shader_id);
    glDeleteShader(frag_shader_id);
    vert_shader_id = 0;
    frag_shader_id = 0;
    
    return 0;
}




void AircraftSprite::draw(GLFWwindow* window, const avialib::Aircraft& aircraft)
{
    glUseProgram(shader_id);

    /* Enable alpha blending so transparent pixels around the PNG don't draw a solid box */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    const float sprite_size = 10.0f;
    glm::mat4 model(1.0f);

    /* glm::translate build or applies a 3D translation matrix to move objects or coordinates along X, Y and Z axes.
       First argument is an existing glm::mat4 matrix. Using (1.0f) defines an identify matrix.
       Second argument is a glm::vec3(x, y, z) offset specifying how far to move along each axis.
     */

    /* scale -> rotate -> translate */
    model = glm::translate(model, glm::vec3(aircraft.position()));
    model = glm::rotate(model, static_cast<float>(0 /*glm::radians(aircraft.heading())*/), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(3*sprite_size, 3*sprite_size, 1.0f));

    int frame_buffer_width = 0;
    int frame_buffer_height = 0;
    glfwGetFramebufferSize(window, &frame_buffer_width, &frame_buffer_height);
    const float half_height = static_cast<float>(frame_buffer_height) / 2.0f;
    const float half_width = static_cast<float>(frame_buffer_width) / 2.0f;

    glm::mat4 view(1.0f);
    glm::mat4 projection = glm::ortho(-half_width, half_width, -half_height, half_height, -1.0f, 1.0f);
    glm::mat4 model_view_projection = projection * view * model;


    // 3. Upload uniforms
    const GLint mvp_loc = glGetUniformLocation(shader_id, "model_view_projection");
    if(mvp_loc != -1)
	glUniformMatrix4fv(mvp_loc, 1, GL_FALSE, glm::value_ptr(model_view_projection));

    const GLint texture_loc = glGetUniformLocation(shader_id, "aircraft_texture");
    if(texture_loc != -1){
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture_id);
	glUniform1i(texture_loc, 0);
    }

    // 4. Draw vertices
    glBindVertexArray(vao_id);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}


AircraftSprite::~AircraftSprite()
{
    glDeleteTextures(1, &texture_id);
    glDeleteBuffers(1, &vbo_id);
    glDeleteVertexArrays(1, &vao_id);
    glDeleteShader(vert_shader_id);
    glDeleteShader(frag_shader_id);
    glDeleteProgram(shader_id);
}
