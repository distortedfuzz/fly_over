#version 330 core
layout(location = 0) in vec2 position;

out vec2 norm_device_pos;


void main() {
    norm_device_pos = position;
    gl_Position = vec4(position, 0.0, 1.0);
}