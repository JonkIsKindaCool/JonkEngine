#include "game/internal/VAO.hpp"

VAO::VAO() {
    glGenVertexArrays(1, &id);
}

VAO::~VAO() {
    if (id) glDeleteVertexArrays(1, &id);
}

VAO::VAO(VAO&& other) noexcept : id(other.id) {
    other.id = 0;
}

void VAO::bind()   const { glBindVertexArray(id); }
void VAO::unbind() const { glBindVertexArray(0);  }

void VAO::attribPointer(GLuint index, GLint size, GLenum type,
                        GLsizei stride, const void* offset,
                        bool normalized) const
{
    bind();
    glEnableVertexAttribArray(index);
    glVertexAttribPointer(index, size, type,
                          normalized ? GL_TRUE : GL_FALSE,
                          stride, offset);
}