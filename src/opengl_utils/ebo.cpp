#include "ebo.h"

EBO::EBO() {
    glGenBuffers(1, &id);
}

EBO::~EBO() {
    glDeleteBuffers(1, &id);
}

void EBO::bind() const {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id);
}

void EBO::unbind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EBO::delete_buffer() const {
    glDeleteBuffers(1, &id);
}

void EBO::set_data(const GLuint* data, GLsizei size) const {
    bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
}

void EBO::set_data(const std::vector<uint32_t>& data) const {
    bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(uint32_t)),
                                            data.data(), GL_DYNAMIC_DRAW);
}