#include "game/internal/VBO.hpp"

VBO::VBO(GLenum target) : target(target) {
    glGenBuffers(1, &id);
}

VBO::~VBO() {
    if (id) glDeleteBuffers(1, &id);
}

VBO::VBO(VBO&& other) noexcept
    : id(other.id), target(other.target)
{
    other.id = 0;
}

void VBO::bind()   const { glBindBuffer(target, id); }
void VBO::unbind() const { glBindBuffer(target, 0);  }

void VBO::upload(const void* data, size_t sizeBytes, GLenum usage) const {
    bind();
    glBufferData(target, sizeBytes, data, usage);
}

void VBO::uploadSub(const void* data, size_t offsetBytes, size_t sizeBytes) const {
    bind();
    glBufferSubData(target, offsetBytes, sizeBytes, data);
}