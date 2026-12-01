#version 330 core
in vec2 norm_device_pos;
out vec4 frag_color;

uniform sampler2D hdr_map;

void main(){

    vec2 uv_coords = norm_device_pos * 0.5 + 0.5;
    vec3 color_val = texture(hdr_map, uv_coords).rgb;

    float avg_luminance = clamp(exp(textureLod(hdr_map, uv_coords, 10000.0).a), 0.1, 2.0);

    // exposure
    float exposure = 1.0 / (avg_luminance + 0.00001);
    color_val = color_val * exposure;

    // reinhard
    color_val = color_val / (color_val + vec3(1.0));

    // gamma correction
    color_val = pow(color_val, vec3(1.0/2.2));

    frag_color = vec4(color_val, 1.0);
}