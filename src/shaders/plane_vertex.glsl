#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv_coord;

uniform mat4 MVP;
uniform mat3 normal_matrix;
out vec3 fragment_normal;
out vec2 uv;

void main() {
    gl_Position = MVP * vec4(position, 1.0);
    fragment_normal = normalize(normal_matrix * normal);
    uv = uv_coord;
}