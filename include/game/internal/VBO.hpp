#pragma once
#include <glad/glad.h>
#include <cstddef>

class VBO
{
private:
    GLuint id = 0;
    GLenum target = GL_ARRAY_BUFFER;

public:
    explicit VBO(GLenum target = GL_ARRAY_BUFFER);
    ~VBO();

    VBO(const VBO &) = delete;
    VBO(VBO &&other) noexcept;

    void bind() const;
    void unbind() const;

    void upload(const void *data, size_t sizeBytes,
                GLenum usage = GL_DYNAMIC_DRAW) const;

    void uploadSub(const void *data, size_t offsetBytes,
                   size_t sizeBytes) const;

    GLuint getId() const { return id; }
};