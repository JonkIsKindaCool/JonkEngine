#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <unordered_map>
#include <cstdint>

class Shader
{
public:
    Shader() = default;
    Shader(const std::string& vertexPath, const std::string& fragmentPath);

    static Shader FromSource(const std::string& vertexSrc, const std::string& fragmentSrc);

    ~Shader();

    Shader(const Shader&)            = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    void Bind()   const;
    void Unbind() const;

    uint32_t GetID()    const { return m_RendererID; }
    bool     IsValid()  const { return m_RendererID != 0; }

    void SetInt      (const std::string& name, int value);
    void SetIntArray (const std::string& name, int* values, uint32_t count);
    void SetFloat    (const std::string& name, float value);
    void SetFloat2   (const std::string& name, const glm::vec2& value);
    void SetFloat3   (const std::string& name, const glm::vec3& value);
    void SetFloat4   (const std::string& name, const glm::vec4& value);
    void SetMat3     (const std::string& name, const glm::mat3& matrix);
    void SetMat4     (const std::string& name, const glm::mat4& matrix);
    void SetBool     (const std::string& name, bool value);

private:
    void Compile(const std::string& vertexSrc, const std::string& fragmentSrc);

    static uint32_t CompileShader(GLenum type, const std::string& src);
    static bool     CheckCompileErrors(uint32_t shader, GLenum type);
    static bool     CheckLinkErrors(uint32_t program);
    static std::string ReadFile(const std::string& filepath);

    int GetUniformLocation(const std::string& name);

    uint32_t m_RendererID = 0;
    std::unordered_map<std::string, int> m_UniformCache;
};