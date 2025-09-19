#version 430 core

layout (location = 0) in vec4 position;
layout (location = 1) in ivec3 offset;
layout (location = 2) in int face;

uniform mat4 u_camera;

out float brightness;
flat out vec3 v_position;

vec3 face_offsets[6] = vec3[6](
    vec3(0 + position.x, 0 + position.y, 0 + position.z),
    vec3(1 + position.x, 0 + position.y, 1 - position.z),
    vec3(0 + position.z, 0 + position.x, 0 + position.y),
    vec3(0 + position.z, 1 + position.x, 1 - position.y),
    vec3(1 - position.z, 0 + position.y, 0 + position.x),
    vec3(0 + position.z, 0 + position.y, 1 + position.x)
);

float brightnesses[6] = float[6](0.8, 0.8, 0.4, 1.0, 0.6, 0.6);

void main() {
    brightness = brightnesses[face];
    vec3 new_position = face_offsets[face];
    vec3 offset_position = vec3(new_position.x + offset.x, new_position.y + offset.y, new_position.z + offset.z);
    v_position = offset_position;
    gl_Position = u_camera * vec4(offset_position, position.w);
}
