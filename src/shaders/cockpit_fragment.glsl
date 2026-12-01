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

    vec4 object_color = vec4(0.09, 0.29, 0.93, 1.0);

    frag_color = vec4(mix(object_color.rgb, reflection, 0.1), 1.0);

    float luminance = dot(frag_color.rgb, vec3(0.2126, 0.7152, 0.0722));
    frag_color = vec4(frag_color.rgb, log(luminance + 0.00001));
}