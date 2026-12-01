#ifndef TERRAIN_GENERATOR_TEXTURE_H
#define TERRAIN_GENERATOR_TEXTURE_H
#include <GL/glew.h>
#include <string>

struct texture {
    GLuint id = 0;

    void load(const std::string& path);
    void bind(int texture_place) const;
    void unbind();
};



#endif //TERRAIN_GENERATOR_TEXTURE_H