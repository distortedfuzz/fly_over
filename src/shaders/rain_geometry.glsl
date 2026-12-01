#version 430 core

layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

uniform mat4 view_projection;
uniform vec3 camera_position;
uniform vec2 half_size;

in vec3 world_pos[];
flat in uint state[];
flat in float animation_time[];

out vec2 g_uv;
flat out uint g_state;
flat out float g_animation;

void main() {
    if (state[0] == 2) return;

    vec3 world_position = world_pos[0];
    vec3 world_up = vec3(0.0, 1.0, 0.0);
    vec3 to_camera = normalize(camera_position - world_position);
    vec3 right = normalize(cross(world_up, to_camera));

    vec3 right_offset = right * half_size.x;
    vec3 up_offset = world_up * half_size.y;

    gl_Position = view_projection * vec4(world_position - right_offset - up_offset, 1.0);
    g_uv = vec2(0.0, 0.0);
    g_state = state[0];
    g_animation = animation_time[0];
    EmitVertex();

    gl_Position = view_projection * vec4(world_position + right_offset - up_offset, 1.0);
    g_uv = vec2(1.0, 0.0);
    g_state = state[0];
    g_animation = animation_time[0];
    EmitVertex();

    gl_Position = view_projection * vec4(world_position - right_offset + up_offset, 1.0);
    g_uv = vec2(0.0, 1.0);
    g_state = state[0];
    g_animation = animation_time[0];
    EmitVertex();

    gl_Position = view_projection * vec4(world_position + right_offset + up_offset, 1.0);
    g_uv = vec2(1.0, 1.0);
    g_state = state[0];
    g_animation = animation_time[0];
    EmitVertex();

    EndPrimitive();
}