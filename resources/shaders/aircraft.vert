#version 330 core

// Per-vertex inputs from the vextex buffer object (VBO)

// 2D local position (xy) of this vertex on the primitive 
layout (location = 0) in vec2 primitive_local_pos;

// 2D texture coordinate (st) of the aircraft image
layout (location = 1) in vec2 tex_coords;

// Matrix constant across the whole draw (set via glUniformmatrix4fv in draw())
// Combined Projection * View * Model matrix uploaded from C++ via glUniformMatrix4fv
// Transforms local quad coordinates -> world space -> camera/view space -> clip space
uniform mat4 model_view_projection;


// Forwarded texture coordinate that the fragment shader will use to sample the aircraft's image
out vec2 interp_tex_coords;

void main()
{
    // Pass this vertex's texture coordinate along so OpenGL interpolates it
    // across the interior of each triangle for the fragment shader
    interp_tex_coords = tex_coords;

    // Build a 4D homogeneous position vector:
    //   x, y = 2D quad position from the VBO
    //   z = 0.0 (flat 2D sprite plane)
    //   w = 1.0 (marks this as a position/point so translation matrices apply)
    vec4 quad_local_pos_homogeneous = vec4(primitive_local_pos, 0.0, 1.0);

    // Built-in GLSL output: final vertex position in clip space
    gl_Position = model_view_projection * quad_local_pos_homogeneous;
}

