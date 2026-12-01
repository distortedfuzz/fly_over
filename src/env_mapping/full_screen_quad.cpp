#include "full_screen_quad.h"


static constexpr GLfloat quad_verts[] = {
    -1.0f,  1.0f,
    -1.0f, -1.0f,
     1.0f,  1.0f,
     1.0f, -1.0f,
};

void full_screen_quad::init() const {
    vertex_array.bind();

    position_buffer.set_data(quad_verts, 8 * sizeof(GLfloat));
    VAO::set_attribute(0, 2, 2 * sizeof(GLfloat), 0);
    VAO::unbind();
}

void full_screen_quad::draw() const {
    vertex_array.bind();

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    VAO::unbind();
}