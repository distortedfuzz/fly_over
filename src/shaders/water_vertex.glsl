#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 MVP;
uniform mat4 view_matrix;
uniform float time;
uniform float height;
out vec3 fragment_normal;
out vec3 world_position;

float cos_wave_height(vec3 position) {
    float w = 0.0;
    w += 2000.0 * cos(0.00007 * position.x + time * 1.5);
    w += 1500.0 * cos(0.00009 * position.z + time * 0.9);
    w += 1000.0  * cos(0.00012 * (position.x + position.z) + time * 2.3);
    return w;
}

void main() {
    vec3 vertex_position = position;

    vertex_position.y = height + cos_wave_height(position);

    float current_wave_height = cos_wave_height(position);
    float offset_x_height = cos_wave_height(position + vec3(100.0, 0.0, 0.0));
    float offset_z_height = cos_wave_height(position + vec3(0.0, 0.0, 100.0));

    vec3 surface_tangent_x = normalize(vec3(100.0, offset_x_height - current_wave_height, 0.0));
    vec3 surface_tangent_z = normalize(vec3(0.0, offset_z_height - current_wave_height, 100.0));
    fragment_normal = normalize(cross(surface_tangent_x, surface_tangent_z));

    world_position = vertex_position;
    gl_Position = MVP * vec4(vertex_position, 1.0);
}