#version 430 core

struct particle {
    vec3 position;
    float speed;
    uint state;
    uint rng_seed;
    float animation_time;
    float padding;
};

layout(std430, binding = 0) buffer particle_buffer {
    particle particles[];
};

uniform vec3 camera_position;

out vec3 world_pos;
flat out uint state;
flat out float animation_time;

void main() {
    particle p = particles[gl_VertexID];
    world_pos = camera_position + p.position;
    state = p.state;
    animation_time = p.animation_time;
}