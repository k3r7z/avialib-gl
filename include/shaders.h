/**
 * @file
 */

#ifndef SHADERS_H
#define SHADERS_H
#include <glad/gl.h>
#include <string>


/**
 * @namespace shaders
 * @brief Integrates functions related to shaders manipulation
 */
namespace shaders
{

    /**
     * @brief Compiles a shader
     *
     * @param [in] type The type of the shader
     * @param [in] path The path of the source code
     * @return The shader ID of -1 if it couldn't be created
     */ 
    GLuint compile_shader(GLenum type, const char* path);


    /**
     * @brief Reads and returns the shader's source code
     * @param[in] path The path to the source code
     * @return The source code
     */
    std::string get_shader_source(const char* path);

}


#endif
