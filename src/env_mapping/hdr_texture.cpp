#include "hdr_texture.h"
#define STB_IMAGE_IMPLEMENTATION
#include <iostream>
#include <ostream>
#include "../../deps/stb_image.h"
#include <vector>

GLuint load_hdr_texture(const char* path) {

    stbi_set_flip_vertically_on_load(true);

    int width, height;
    int channels;

    float* data = stbi_loadf(path, &width, &height, &channels, 0);
    if(!data) {
        std::cout << "Failed to load texture: " << path << std::endl;
        return 0;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height,
                    0, GL_RGB, GL_FLOAT, data);

    // repeat texture horizontally if out of bounds
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    // clamp texture vertically if out of bounds
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    // bilinear filtering when texture is far
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    // bilinear filtering when texture is close
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return texture;
}

glm::vec3 find_sun_direction(GLuint hdr_tex) {
    glBindTexture(GL_TEXTURE_2D, hdr_tex);
    int w = 0, h = 0;
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH,  &w);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &h);

    std::vector<float> pixels(static_cast<size_t>(w) * h * 3);   // assumes RGB
    glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_FLOAT, pixels.data());

    float max_lum = -1.0f;
    int best_i = 0, best_j = 0;
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            size_t idx = (static_cast<size_t>(j) * w + i) * 3;
            float lum = 0.2126f * pixels[idx] + 0.7152f * pixels[idx + 1] + 0.0722f * pixels[idx + 2];
            if (lum > max_lum) {
                max_lum = lum;
                best_i = i;
                best_j = j;
            }
        }
    }

    // pixel -> uv -> direction (inverse of sample_sphere)
    float u = (static_cast<float>(best_i) + 0.5f) / static_cast<float>(w);
    float v = (static_cast<float>(best_j) + 0.5f) / static_cast<float>(h);

    const float PI = 3.14159265359f;
    float phi   = (u - 0.5f) * 2.0f * PI;
    float theta = (v - 0.5f) * PI;

    float y = sin(theta);
    float r = cos(theta);
    float x = r * cos(phi);
    float z = r * sin(phi);

    return glm::normalize(glm::vec3(x, y, z));
}