#version 430 core

in vec2 g_uv;
flat in uint g_state;
flat in float g_animation;

uniform sampler2D rain_sprite;
uniform float hit_duration;

out vec4 frag_color;
void main() {
    int frame;

    if (g_state == 0u) {
        frame = 0;
    } else {
        float current_splash = clamp(g_animation / hit_duration, 0.0, 1.0);
        frame = 1 + int(current_splash * 3.0);
        frame = min(frame, 3);
    }

    vec2 sheet_uv = vec2((float(frame) + g_uv.x) / 4.0, g_uv.y);

    vec4 texel = texture(rain_sprite, sheet_uv);

    if (texel.a < 0.05){
        discard;
    }

    frag_color = texel;
}