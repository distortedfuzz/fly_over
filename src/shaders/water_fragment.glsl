#version 330 core
out vec4 frag_color;
uniform vec3 camera_position;
uniform samplerCube hdr_env_map;
in vec3 fragment_normal;
in vec3 world_position;

void main() {
    vec3 normal = normalize(fragment_normal);
    vec3 view_dir = normalize(camera_position - world_position);
    vec3 reflect_dir = reflect(-view_dir, normal);

    vec3 reflection = texture(hdr_env_map, reflect_dir).rgb;

    vec3 water_color = vec3(0.02, 0.08, 0.40);

    float fresnel = pow(1.0 - max(dot(normal, view_dir), 0.0), 5.0);
    fresnel = mix(0.02, 0.2, fresnel);

    vec3 color = mix(water_color, reflection, fresnel);

    frag_color = vec4(color, 1.0);

    float luminance = dot(frag_color.rgb, vec3(0.2126, 0.7152, 0.0722));
    frag_color = vec4(frag_color.rgb, log(luminance + 0.00001));
}