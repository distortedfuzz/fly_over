#version 330 core
out vec4 frag_color;
in float height;
uniform float p30, p60, p80, p95, min_height, max_height;
uniform int mode;
uniform vec3 light_direction;
in vec3 fragment_normal;

void main() {
    vec4 level1 = vec4(0.1, 0.356, 0.07, 1.0);
    vec4 level2 = vec4(0.33, 0.756, 0.286, 1.0);
    vec4 level3 = vec4(0.447, 0.20, 0.035, 1.0);
    vec4 level4 = vec4(0.66, 0.45, 0.286, 1.0);
    vec4 level5 = vec4(0.93, 0.93, 0.93, 1.0);
    vec4 level6 = vec4(1.0, 1.0, 1.0, 1.0);

    vec4 object_color;

    if(height < p30){
        float inter_height = (height - min_height) / (p30 - min_height);
        object_color = mix(level1, level2, inter_height);
    }else if(height < p60){
        float inter_height = (height - p30) / (p60 - p30);
        object_color = mix(level2, level3, inter_height);
    }else if(height < p80){
        float inter_height = (height - p60) / (p80 - p60);
        object_color = mix(level3, level4, inter_height);
    }else if(height < p95){
        float inter_height = (height - p80) / (p95 - p80);
        object_color = mix(level4, level5, inter_height);
    }else{
        float inter_height = (height - p95) / (max_height - p95);
        object_color = mix(level5, level6, inter_height);
    }


    if(mode == 1){

        frag_color = object_color;

    }else if(mode == 2){

        vec3 light_color = vec3(1.0, 1.0, 1.0);
        vec4 ambient = vec4(0.1 * light_color, 1.0);

        vec3 normal = normalize(fragment_normal);

        float diff = max(dot(normal, light_direction), 0.0);
        vec4 diffuse = vec4(diff * light_color, 1.0);
        vec4 result = (ambient + diffuse) * object_color;
        frag_color = result;

    }else if(mode == 3){

        frag_color = vec4(fragment_normal * 0.5 + 0.5, 1.0);

    }

    float luminance = dot(frag_color.rgb, vec3(0.2126, 0.7152, 0.0722));
    frag_color = vec4(frag_color.rgb, log(luminance + 0.00001));

}