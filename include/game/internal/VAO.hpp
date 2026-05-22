#pragma once
#include <glad/glad.h>

class VAO {
private:
    GLuint id = 0;

public:
    VAO();
    ~VAO();

    VAO(const VAO&)            = delete;
    VAO(VAO&& other) noexcept;

    void bind()   const;
    void unbind() const;

    GLuint getId() const { return id; }

    void attribPointer(GLuint index,
                       GLint  size,
                       GLenum type,
                       GLsizei stride,
                       const void* offset,
                       bool normalized = false) const;
};