#version 330 core
in vec2 norm_device_pos;
out vec4 frag_color;
uniform samplerCube hdr_map;
uniform mat4 inv_projection;
uniform mat4 inv_view;

void main() {
    vec4 clip_coordinate = vec4(norm_device_pos, 1.0, 1.0);

    vec4 view_space = inv_projection * clip_coordinate;
    view_space = vec4(view_space.xy, -1.0, 0.0);

    vec3 world_dir = normalize((inv_view * view_space).xyz);

    vec3 color = texture(hdr_map, world_dir).rgb;

    frag_color = vec4(color, 1.0);

    float luminance = dot(frag_color.rgb, vec3(0.2126, 0.7152, 0.0722));
    frag_color = vec4(frag_color.rgb, log(luminance + 0.00001));
}