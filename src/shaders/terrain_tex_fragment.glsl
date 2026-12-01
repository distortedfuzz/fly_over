#version 330 core
out vec4 frag_color;
in float height;
uniform float p40, p60, p80, p98, min_height, max_height;
uniform int mode;
in vec3 fragment_normal;
in vec2 uv;
uniform sampler2D shore_tex;
uniform sampler2D grass_tex;
uniform sampler2D rock_tex;
uniform sampler2D snow_tex;
uniform samplerCube hdr_env_map;


const float PI = 3.14159265359;

vec2 direction_uv_conversion(vec3 direction) {
    float u = atan(direction.z, direction.x) / (2.0 * PI) + 0.5;
    float v = asin(clamp(direction.y, -1.0, 1.0)) / PI + 0.5;
    return vec2(u, v);
}

void main() {
    float tiling = 50.0;
    vec3 col_shore = texture(shore_tex, uv * tiling).rgb;
    vec3 col_grass = texture(grass_tex, uv * tiling).rgb;
    vec3 col_rock = texture(rock_tex, uv * tiling).rgb;
    vec3 col_snow = texture(snow_tex, uv * tiling).rgb;


    vec3 albedo = col_shore;

    if(height < p40){
        float t = (height - min_height) / (p40 - min_height);
        albedo = mix(col_shore, col_grass, t);
    }else if(height < p60){
        float t = (height - p40) / (p60 - p40);
        albedo = mix(col_grass, col_rock, t);
    }else if(height >= p60){
        float t = smoothstep(p60, p98, height);
        albedo = mix(col_rock, col_snow, t);
    }

    vec4 object_color = vec4(albedo, 1.0);

    vec3 normal = normalize(fragment_normal);
    vec3 env_light = texture(hdr_env_map, normal).rgb;
    vec3 result = (0.1 + 0.9 * max(dot(normal, vec3(0,1,0)), 0.0)) * env_light * albedo;

    frag_color = vec4(result, 1.0);

    float luminance = dot(frag_color.rgb, vec3(0.2126, 0.7152, 0.0722));
    frag_color = vec4(frag_color.rgb, log(luminance + 0.00001));

}