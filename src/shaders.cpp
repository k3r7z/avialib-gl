#include "shaders.h"
#include <cstdio>
#include <glad/gl.h>
#include <cassert>

namespace shaders
{
    GLuint compile_shader(GLenum type, const char* path)
    {
	GLuint shader_id = glCreateShader(type);
	assert(shader_id != 0);
	glShaderSource(shader_id, 1, &path, nullptr);

	int success = 0;
	glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
	if(success == 0){
	    char log[512];
	    glGetShaderInfoLog(shader_id, sizeof(log), nullptr, log);
	    std::fprintf(stderr, "Shader compile error: %s\n", log);
	    glDeleteShader(shader_id);
	    return 0;
	}
	return shader_id;
    }
}
