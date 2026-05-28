#include "game/renderer/Shader.hpp"
#include "game/utils/Logger.hpp"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const std::string &vertexPath, const std::string &fragmentPath)
{
    Compile(ReadFile(vertexPath), ReadFile(fragmentPath));
}

Shader Shader::FromSource(const std::string &vertexSrc, const std::string &fragmentSrc)
{
    Shader s;
    s.Compile(vertexSrc, fragmentSrc);
    return s;
}

Shader::~Shader()
{
    if (m_RendererID)
        glDeleteProgram(m_RendererID);
}

Shader::Shader(Shader &&other) noexcept
    : m_RendererID(other.m_RendererID), m_UniformCache(std::move(other.m_UniformCache))
{
    other.m_RendererID = 0;
}

Shader &Shader::operator=(Shader &&other) noexcept
{
    if (this != &other)
    {
        if (m_RendererID)
            glDeleteProgram(m_RendererID);
        m_RendererID = other.m_RendererID;
        m_UniformCache = std::move(other.m_UniformCache);
        other.m_RendererID = 0;
    }
    return *this;
}

void Shader::Bind() const { glUseProgram(m_RendererID); }
void Shader::Unbind() const { glUseProgram(0); }

void Shader::SetInt(const std::string &name, int value)
{
    glUniform1i(GetUniformLocation(name), value);
}

void Shader::SetIntArray(const std::string &name, int *values, uint32_t count)
{
    glUniform1iv(GetUniformLocation(name), static_cast<GLsizei>(count), values);
}

void Shader::SetFloat(const std::string &name, float value)
{
    glUniform1f(GetUniformLocation(name), value);
}

void Shader::SetFloat2(const std::string &name, const glm::vec2 &value)
{
    glUniform2f(GetUniformLocation(name), value.x, value.y);
}

void Shader::SetFloat3(const std::string &name, const glm::vec3 &value)
{
    glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
}

void Shader::SetFloat4(const std::string &name, const glm::vec4 &value)
{
    glUniform4f(GetUniformLocation(name), value.x, value.y, value.z, value.w);
}

void Shader::SetMat3(const std::string &name, const glm::mat3 &matrix)
{
    glUniformMatrix3fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::SetMat4(const std::string &name, const glm::mat4 &matrix)
{
    glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::SetBool(const std::string &name, bool value)
{
    glUniform1i(GetUniformLocation(name), static_cast<int>(value));
}

void Shader::Compile(const std::string &vertexSrc, const std::string &fragmentSrc)
{
    uint32_t vert = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    uint32_t frag = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

    if (!vert || !frag)
    {
        if (vert)
            glDeleteShader(vert);
        if (frag)
            glDeleteShader(frag);
        return;
    }

    m_RendererID = glCreateProgram();
    glAttachShader(m_RendererID, vert);
    glAttachShader(m_RendererID, frag);
    glLinkProgram(m_RendererID);

    if (!CheckLinkErrors(m_RendererID))
    {
        glDeleteProgram(m_RendererID);
        m_RendererID = 0;
    }

    glDetachShader(m_RendererID, vert);
    glDetachShader(m_RendererID, frag);
    glDeleteShader(vert);
    glDeleteShader(frag);
}

uint32_t Shader::CompileShader(GLenum type, const std::string &src)
{
    uint32_t id = glCreateShader(type);
    const char *raw = src.c_str();
    glShaderSource(id, 1, &raw, nullptr);
    glCompileShader(id);

    if (!CheckCompileErrors(id, type))
    {
        glDeleteShader(id);
        return 0;
    }
    return id;
}

bool Shader::CheckCompileErrors(uint32_t shader, GLenum type)
{
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char info[1024];
        glGetShaderInfoLog(shader, sizeof(info), nullptr, info);
        const char *typeName = (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT";
        FATAL("[Shader] Compiling error (%s):\n%s", typeName, info);
    }
    return static_cast<bool>(success);
}

bool Shader::CheckLinkErrors(uint32_t program)
{
    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        FATAL("[Shader] Linking Error %s", log);
    }
    return static_cast<bool>(success);
}

std::string Shader::ReadFile(const std::string &filepath)
{
    std::ifstream file(filepath, std::ios::in | std::ios::binary);
    if (!file)
    {
        FATAL("[Shader] Couldn't open file %s", filepath.c_str());
        return {};
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

int Shader::GetUniformLocation(const std::string &name)
{
    auto it = m_UniformCache.find(name);
    if (it != m_UniformCache.end())
        return it->second;

    int location = glGetUniformLocation(m_RendererID, name.c_str());
    if (location == -1)
    {
        FATAL("[Shader] Uniform not found %s", name.c_str());
    }

    m_UniformCache[name] = location;
    return location;
}