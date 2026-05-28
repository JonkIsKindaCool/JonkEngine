#include "game/renderer/Renderer2D.hpp"

#include "game/graphics/Mesh.hpp"

#include "game/renderer/Vertex2D.hpp"
#include "game/renderer/Shader.hpp"

#include "game/internal/VAO.hpp"
#include "game/internal/VBO.hpp"
#include "game/internal/EBO.hpp"
#include "game/internal/CONSTANTS.hpp"

#include "game/utils/Logger.hpp"

#include <glad/glad.h>

#include <glm/gtc/matrix_transform.hpp>

#include <array>
#include <cstring>
#include <vector>

namespace
{

    constexpr uint32_t MAX_QUADS = 10000;
    constexpr uint32_t MAX_VERTICES = MAX_QUADS * 4;
    constexpr uint32_t MAX_INDICES = MAX_QUADS * 6;
    constexpr uint32_t MAX_TEX_SLOTS = 8;

    struct BatchData
    {
        VAO *vao = nullptr;
        VBO *vbo = nullptr;
        EBO *ebo = nullptr;
        Shader *shader = nullptr;

        Vertex2D *vertexBufferBase = nullptr;
        Vertex2D *vertexBufferPtr = nullptr;

        uint32_t vertexCount = 0;
        uint32_t indexCount = 0;

        std::vector<uint32_t> indices;

        uint32_t textureSlots[MAX_TEX_SLOTS] = {};
        uint32_t textureSlotIndex = 1;

        uint32_t whiteTextureID = 0;
    };

    static BatchData *s_Data = nullptr;

    static float resolveTexSlot(uint32_t texID)
    {
        for (uint32_t i = 1; i < s_Data->textureSlotIndex; i++)
        {
            if (s_Data->textureSlots[i] == texID)
                return static_cast<float>(i);
        }

        if (s_Data->textureSlotIndex >= MAX_TEX_SLOTS)
            return -1.0f;

        uint32_t slot = s_Data->textureSlotIndex;

        s_Data->textureSlots[slot] = texID;
        s_Data->textureSlotIndex++;

        return static_cast<float>(slot);
    }

    static void flushAndReset()
    {
        Renderer2D::flush();

        s_Data->vertexBufferPtr = s_Data->vertexBufferBase;
        s_Data->vertexCount = 0;
        s_Data->indexCount = 0;
        s_Data->textureSlotIndex = 1;

        s_Data->indices.clear();
    }

}

void Renderer2D::init()
{
    if (s_Data)
    {
        WARN("[Renderer2D] Already initialized");
        return;
    }

    s_Data = new BatchData();

    s_Data->vertexBufferBase = new Vertex2D[MAX_VERTICES];
    s_Data->vertexBufferPtr = s_Data->vertexBufferBase;

    s_Data->vao = new VAO();
    s_Data->vbo = new VBO(GL_ARRAY_BUFFER);
    s_Data->ebo = new EBO();
    s_Data->shader = new Shader();

    *s_Data->shader = Shader::FromSource(
        BATCH_VERTEX_SHADER,
        BATCH_FRAGMENT_SHADER);

    s_Data->vao->bind();

    s_Data->vbo->upload(
        nullptr,
        MAX_VERTICES * sizeof(Vertex2D),
        GL_DYNAMIC_DRAW);

    constexpr GLsizei stride = sizeof(Vertex2D);

    s_Data->vao->attribPointer(
        0,
        3,
        GL_FLOAT,
        stride,
        (void *)offsetof(Vertex2D, position));

    s_Data->vao->attribPointer(
        1,
        4,
        GL_FLOAT,
        stride,
        (void *)offsetof(Vertex2D, color));

    s_Data->vao->attribPointer(
        2,
        2,
        GL_FLOAT,
        stride,
        (void *)offsetof(Vertex2D, texCoord));

    s_Data->vao->attribPointer(
        3,
        1,
        GL_FLOAT,
        stride,
        (void *)offsetof(Vertex2D, texIndex));

    s_Data->vao->attribPointer(
        4,
        1,
        GL_FLOAT,
        stride,
        (void *)offsetof(Vertex2D, tilingFactor));

    s_Data->ebo->bind();

    s_Data->ebo->upload(
        nullptr,
        MAX_INDICES * sizeof(uint32_t),
        GL_DYNAMIC_DRAW);

    uint32_t white = 0xffffffff;

    glGenTextures(1, &s_Data->whiteTextureID);

    glBindTexture(GL_TEXTURE_2D, s_Data->whiteTextureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        1,
        1,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        &white);

    s_Data->textureSlots[0] = s_Data->whiteTextureID;

    s_Data->shader->Bind();

    int samplers[MAX_TEX_SLOTS];

    for (int i = 0; i < MAX_TEX_SLOTS; i++)
        samplers[i] = i;

    s_Data->shader->SetIntArray(
        "u_Textures",
        samplers,
        MAX_TEX_SLOTS);

    s_Data->vao->unbind();

    LOG(
        "[Renderer2D] Initialized (max quads: %u, tex slots: %u)",
        MAX_QUADS,
        MAX_TEX_SLOTS);
}

void Renderer2D::shutdown()
{
    if (!s_Data)
        return;

    delete[] s_Data->vertexBufferBase;

    delete s_Data->vao;
    delete s_Data->vbo;
    delete s_Data->ebo;
    delete s_Data->shader;

    glDeleteTextures(1, &s_Data->whiteTextureID);

    delete s_Data;

    s_Data = nullptr;
}

void Renderer2D::begin(const glm::mat4 &viewProjection)
{
    s_Data->shader->Bind();

    s_Data->shader->SetMat4(
        "u_ViewProjection",
        viewProjection);

    s_Data->vertexBufferPtr = s_Data->vertexBufferBase;
    s_Data->vertexCount = 0;
    s_Data->indexCount = 0;
    s_Data->textureSlotIndex = 1;

    s_Data->indices.clear();
}

void Renderer2D::flush()
{
    if (s_Data->indexCount == 0)
        return;

    uint32_t vertexDataSize = static_cast<uint32_t>(
        reinterpret_cast<uint8_t *>(s_Data->vertexBufferPtr) -
        reinterpret_cast<uint8_t *>(s_Data->vertexBufferBase));

    s_Data->vbo->bind();

    s_Data->vbo->uploadSub(
        s_Data->vertexBufferBase,
        0,
        vertexDataSize);

    s_Data->ebo->bind();

    s_Data->ebo->upload(
        s_Data->indices,
        GL_DYNAMIC_DRAW);

    for (uint32_t i = 0; i < s_Data->textureSlotIndex; i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);

        glBindTexture(
            GL_TEXTURE_2D,
            s_Data->textureSlots[i]);
    }

    s_Data->shader->Bind();

    s_Data->vao->bind();

    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(s_Data->indices.size()),
        GL_UNSIGNED_INT,
        nullptr);
}

void Renderer2D::drawMesh(
    const Mesh &mesh,
    const Texture *texture)
{
    if (mesh.vertices.empty() || mesh.indices.empty())
        return;

    if (
        s_Data->vertexCount + mesh.vertices.size() >= MAX_VERTICES ||
        s_Data->indexCount + mesh.indices.size() >= MAX_INDICES)
    {
        flushAndReset();
    }

    float texIndex = 0.0f;

    if (texture)
    {
        texIndex = resolveTexSlot(texture->getID());

        if (texIndex < 0.0f)
        {
            flushAndReset();

            texIndex = resolveTexSlot(texture->getID());
        }
    }

    uint32_t vertexOffset = s_Data->vertexCount;

    for (const auto &vertex : mesh.vertices)
    {
        Vertex2D v = vertex;

        v.texIndex = texIndex;

        *s_Data->vertexBufferPtr = v;

        s_Data->vertexBufferPtr++;
        s_Data->vertexCount++;
    }

    for (uint32_t index : mesh.indices)
    {
        s_Data->indices.push_back(
            index + vertexOffset);
    }

    s_Data->indexCount += static_cast<uint32_t>(
        mesh.indices.size());
}