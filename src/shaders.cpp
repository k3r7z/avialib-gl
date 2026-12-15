#include "shaders.h"
#include <fstream>
#include <glad/gl.h>
#include <cassert>
#include <stdexcept>
#include <format>

namespace shaders
{
    std::string get_shader_source(const char* path)
    {
	std::ifstream file{path};
	if(!file)
	    throw std::runtime_error(std::format("Failed to read shader's source code at {}", path));

	std::string source, line;
	while(std::getline(file, line))
	    source += line + '\n';
	return source;
    }


    GLuint compile_shader(GLenum type, const char* path)
    {
	GLuint shader_id = glCreateShader(type);
	if(shader_id == 0)
	    throw std::runtime_error(std::format("Failed to open shader: {}", path));

	std::string source_str;
	try{
	    source_str = get_shader_source(path);
	}
	catch(...){
	    glDeleteShader(shader_id);
	    shader_id = 0;
	    throw;
	}

	const char* source_code = source_str.c_str();
	glShaderSource(shader_id, 1, &source_code, nullptr);
	glCompileShader(shader_id);
	int comp_status = GL_FALSE;
	glGetShaderiv(shader_id, GL_COMPILE_STATUS, &comp_status);
	if(!comp_status){
	    char log[512];
	    glGetShaderInfoLog(shader_id, sizeof(log), nullptr, log);
	    glDeleteShader(shader_id);
	    throw std::runtime_error(std::format("Failed to compilate shader: {}", log));
	}
	return shader_id;
    }
}
