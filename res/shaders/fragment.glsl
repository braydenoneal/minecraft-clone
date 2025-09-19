#version 430 core

layout (location = 0) out vec4 color;

in float brightness;
flat in vec3 v_position;

uniform sampler2DArray u_textures;

void main() {
//    vec4 texture_color = vec4(mod(v_position.x, 16.0f) / 16.0f, mod(v_position.y, 16.0f) / 16.0f, mod(v_position.z, 16.0f) / 16.0f, 1);
    vec4 texture_color = vec4(mod(v_position.y, 128.0f) / 128.0f, mod(v_position.y, 128.0f) / 128.0f, mod(v_position.y, 128.0f) / 128.0f, 1);
    texture_color.rgb *= brightness;
    color = texture_color;
}
