#ifndef SURFACE_GENERATION_EBO_H
#define SURFACE_GENERATION_EBO_H
#include <GL/glew.h>
#include <vector>

struct EBO {
    GLuint id = 0;

    EBO();
    ~EBO();

    void bind() const;
    static void unbind() ;

    void delete_buffer() const;
    void set_data(const GLuint* data, GLsizei size) const;
    void set_data(const std::vector<uint32_t>& data) const;

};

#endif //SURFACE_GENERATION_EBO_H