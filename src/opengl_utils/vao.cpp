#include "vao.h"

VAO::VAO() {
    glGenVertexArrays(1, &id);
}

VAO::~VAO() {
    glDeleteVertexArrays(1, &id);
}

void VAO::bind() const {
    glBindVertexArray(id);
}

void VAO::unbind() {
    glBindVertexArray(0);
}

void VAO::delete_array() const {
    glDeleteVertexArrays(1, &id);
}

void VAO::set_attribute(GLuint slot, GLint count, GLsizei stride, size_t offset) {
    glVertexAttribPointer(slot, count, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offset));
    glEnableVertexAttribArray(slot);
}