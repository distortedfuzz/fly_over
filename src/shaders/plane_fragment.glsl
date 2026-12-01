#version 330 core
out vec4 frag_color;
in vec3 fragment_normal;
in vec2 uv;
uniform sampler2D plane_texture;
uniform samplerCube hdr_env_map;

void main() {
    vec3 texture_color = texture(plane_texture, uv).rgb;
    vec3 normal = normalize(fragment_normal);

    vec3 env_light = texture(hdr_env_map, normal).rgb;
    vec3 result = (0.1 + 0.9 * max(dot(normal, vec3(0,1,0)), 0.0)) * env_light * texture_color;

    frag_color = vec4(result, 1.0);

    float luminance = dot(frag_color.rgb, vec3(0.2126, 0.7152, 0.0722));
    frag_color = vec4(frag_color.rgb, log(luminance + 0.00001));
}