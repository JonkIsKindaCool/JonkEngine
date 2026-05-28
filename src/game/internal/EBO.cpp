#include "game/internal/EBO.hpp"

EBO::EBO()
{
    glGenBuffers(1, &id);
}

EBO::~EBO()
{
    if (id)
        glDeleteBuffers(1, &id);
}

EBO::EBO(EBO &&other) noexcept
    : id(other.id), count(other.count)
{
    other.id = 0;
    other.count = 0;
}

void EBO::bind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id); }
void EBO::unbind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); }

void EBO::upload(const uint32_t *indices, size_t indexCount, GLenum usage)
{
    count = static_cast<GLsizei>(indexCount);
    bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 indexCount * sizeof(uint32_t),
                 indices, usage);
}

void EBO::upload(const std::vector<uint32_t> &indices, GLenum usage)
{
    upload(indices.data(), indices.size(), usage);
}

void EBO::uploadSub(const uint32_t *indices,
                    size_t offset,
                    size_t indexCount)
{
    bind();

    glBufferSubData(
        GL_ELEMENT_ARRAY_BUFFER,
        offset,
        indexCount,
        indices);
}

void EBO::uploadSub(const std::vector<uint32_t> &indices,
                    size_t offset)
{
    uploadSub(
        indices.data(),
        offset,
        indices.size() * sizeof(uint32_t));
}