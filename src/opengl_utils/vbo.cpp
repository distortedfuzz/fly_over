#include "vbo.h"

VBO::VBO() {
    glGenBuffers(1, &id);
}

VBO::~VBO() {
    glDeleteBuffers(1, &id);
}

void VBO::bind() const {
    glBindBuffer(GL_ARRAY_BUFFER, id);
}

void VBO::unbind() {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::delete_buffer() const {
    glDeleteBuffers(1, &id);
}

void VBO::set_data(const GLfloat* data, const GLsizei size) const {
    bind();
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
}

void VBO::set_data(const std::vector<glm::vec2>& data) const {
    bind();
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(glm::vec2)),
                                        data.data(), GL_DYNAMIC_DRAW);
}

void VBO::set_data(const std::vector<glm::vec3>& data) const {
    bind();
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(glm::vec3)),
                                        data.data(), GL_DYNAMIC_DRAW);
}