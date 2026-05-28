#pragma once

#include <glad/glad.h>

#include <vector>
#include <cstdint>

class EBO
{
private:
    GLuint id = 0;
    GLsizei count = 0;

public:
    EBO();
    ~EBO();

    EBO(const EBO&) = delete;
    EBO(EBO&& other) noexcept;

    void bind() const;
    void unbind() const;

    void upload(const uint32_t* indices,
                size_t count,
                GLenum usage = GL_STATIC_DRAW);

    void upload(const std::vector<uint32_t>& indices,
                GLenum usage = GL_STATIC_DRAW);

    void uploadSub(const uint32_t* indices,
                   size_t offset,
                   size_t size);

    void uploadSub(const std::vector<uint32_t>& indices,
                   size_t offset = 0);

    GLsizei getCount() const { return count; }
    GLuint  getId()    const { return id; }
};