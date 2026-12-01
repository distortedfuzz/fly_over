#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv_coord;

uniform mat4 MVP;
uniform float height_scale;
uniform mat4 model;
uniform mat3 normal_matrix;
out float height;
out vec3 fragment_normal;
out vec2 uv;

void main() {
    vec3 scaled_pos = vec3(position.x, position.y * height_scale, position.z);
    gl_Position = MVP * vec4(scaled_pos, 1.0);
    height = position.y;

    fragment_normal = normalize(normal_matrix * normal);
    uv = uv_coord;
}