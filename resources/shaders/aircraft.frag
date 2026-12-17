#version 330 core

in vec2 interp_tex_coords;

uniform sampler2D aircraft_texture;

out vec4 pixel_color;

void main()
{
    // Takes the color of the texel on the interpolated coordinates
    pixel_color = texture(aircraft_texture, interp_tex_coords);
}

