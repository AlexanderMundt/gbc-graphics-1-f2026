#version 430 core

in vec3 position;
in vec3 normal;
in vec2 tcoord;

uniform sampler2D u_texture_a;
uniform sampler2D u_texture_b;
uniform float u_interpolation;

out vec4 frag_colour;

void main()
{
    vec3 color_a = texture(u_texture_a, tcoord).xyz;
    vec3 color_b = texture(u_texture_b, tcoord).xyz;

    vec3 color = mix(color_a, color_b, u_interpolation);
    frag_colour = vec4(color, 1.0);
}
