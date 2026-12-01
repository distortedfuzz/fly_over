#ifndef SURFACE_GENERATION_VAO_H
#define SURFACE_GENERATION_VAO_H
#include <GL/glew.h>


struct VAO {
    GLuint id = 0;

    VAO();
    ~VAO();

    VAO(const VAO&) = delete;
    VAO& operator=(const VAO&) = delete;
    VAO(VAO&& o) = delete;
    VAO& operator=(VAO&& o) = delete;

    void bind() const;
    static void unbind() ;

    void delete_array() const;
    static void set_attribute(GLuint slot, GLint count, GLsizei stride, size_t offset) ;
};
#endif //SURFACE_GENERATION_VAO_H