#ifndef SURFACE_GENERATION_VBO_H
#define SURFACE_GENERATION_VBO_H
#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>

struct VBO {
    GLuint id = 0;

    VBO();
    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;
    VBO(VBO&& o) = delete;
    VBO& operator=(VBO&& o) = delete;

    void bind() const;
    static void unbind() ;
    void set_data(const GLfloat* data, GLsizei size) const;
    void set_data(const std::vector<glm::vec2>& data) const;
    void set_data(const std::vector<glm::vec3>& data) const;
    void delete_buffer() const;
};



#endif //SURFACE_GENERATION_VBO_H