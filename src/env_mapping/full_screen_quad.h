#ifndef TERRAIN_GENERATOR_FULL_SCREEN_QUAD_H
#define TERRAIN_GENERATOR_FULL_SCREEN_QUAD_H
#include <GL/glew.h>
#include "../opengl_utils/vao.h"
#include "../opengl_utils/vbo.h"

struct full_screen_quad {
    VAO vertex_array;
    VBO position_buffer;

    void init() const;
    void draw() const;
};



#endif