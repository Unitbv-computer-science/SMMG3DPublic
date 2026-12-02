#include "smmg/gl/Shader.h"

#include "smmg/core/Log.h"
#include "smmg/core/Paths.h"

#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace smmg::gl {

namespace {

std::vector<Shader*>& Registry()
{
    static std::vector<Shader*> shaders;
    return shaders;
}

// Compileaza o etapa. Intoarce 0 si scrie eroarea in consola daca esueaza.
GLuint CompileStage(GLenum stage, const std::string& path)
{
    std::string source;
    try {
        source = paths::ReadTextFile(path);
    } catch (const std::exception& e) {
        log::Error("{}", e.what());
        return 0;
    }

    GLuint shader = glCreateShader(stage);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        std::string info(static_cast<size_t>(std::max(length, 1)), '\0');
        glGetShaderInfoLog(shader, length, nullptr, info.data());
        log::Error("Eroare de compilare in {}:\n{}", path, info);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

} // namespace

Shader::Shader(std::string vertex, std::string fragment, std::string geometry)
    : vertexPath(std::move(vertex)), fragmentPath(std::move(fragment)), geometryPath(std::move(geometry))
{
    program = Build();
    if (!program) {
        throw std::runtime_error("Shader invalid: " + vertexPath + " + " + fragmentPath);
    }
    Register();
}

Shader::~Shader()
{
    Unregister();
    if (program) {
        glDeleteProgram(program);
    }
}

Shader::Shader(Shader&& other) noexcept
    : program(other.program),
      vertexPath(std::move(other.vertexPath)),
      fragmentPath(std::move(other.fragmentPath)),
      geometryPath(std::move(other.geometryPath)),
      uniformCache(std::move(other.uniformCache))
{
    other.Unregister();
    other.program = 0;
    if (program) {
        Register();
    }
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other) {
        Unregister();
        if (program) {
            glDeleteProgram(program);
        }
        program = other.program;
        vertexPath = std::move(other.vertexPath);
        fragmentPath = std::move(other.fragmentPath);
        geometryPath = std::move(other.geometryPath);
        uniformCache = std::move(other.uniformCache);
        other.Unregister();
        other.program = 0;
        if (program) {
            Register();
        }
    }
    return *this;
}

unsigned int Shader::Build() const
{
    GLuint vs = CompileStage(GL_VERTEX_SHADER, vertexPath);
    GLuint fs = CompileStage(GL_FRAGMENT_SHADER, fragmentPath);
    GLuint gs = geometryPath.empty() ? 0 : CompileStage(GL_GEOMETRY_SHADER, geometryPath);
    const bool stagesOk = vs && fs && (geometryPath.empty() || gs);

    GLuint result = 0;
    if (stagesOk) {
        result = glCreateProgram();
        glAttachShader(result, vs);
        glAttachShader(result, fs);
        if (gs) {
            glAttachShader(result, gs);
        }
        glLinkProgram(result);

        GLint ok = 0;
        glGetProgramiv(result, GL_LINK_STATUS, &ok);
        if (!ok) {
            GLint length = 0;
            glGetProgramiv(result, GL_INFO_LOG_LENGTH, &length);
            std::string info(static_cast<size_t>(std::max(length, 1)), '\0');
            glGetProgramInfoLog(result, length, nullptr, info.data());
            log::Error("Eroare de link pentru {} + {}:\n{}", vertexPath, fragmentPath, info);
            glDeleteProgram(result);
            result = 0;
        }
    }

    // Etapele nu mai sunt necesare dupa link.
    if (vs) glDeleteShader(vs);
    if (fs) glDeleteShader(fs);
    if (gs) glDeleteShader(gs);
    return result;
}

bool Shader::Reload()
{
    if (vertexPath.empty()) {
        return false;
    }
    GLuint fresh = Build();
    if (!fresh) {
        log::Warn("Reincarcarea a esuat, pastrez versiunea veche: {}", vertexPath);
        return false;
    }
    if (program) {
        glDeleteProgram(program);
    }
    program = fresh;
    uniformCache.clear();
    log::Info("Shader reincarcat: {}", fragmentPath);
    return true;
}

void Shader::ReloadAll()
{
    for (Shader* shader : Registry()) {
        shader->Reload();
    }
}

void Shader::Register()
{
    Registry().push_back(this);
}

void Shader::Unregister()
{
    auto& registry = Registry();
    registry.erase(std::remove(registry.begin(), registry.end(), this), registry.end());
}

void Shader::Use() const
{
    glUseProgram(program);
}

int Shader::UniformLocation(const std::string& name) const
{
    auto it = uniformCache.find(name);
    if (it != uniformCache.end()) {
        return it->second;
    }
    const int location = glGetUniformLocation(program, name.c_str());
    uniformCache.emplace(name, location);
    return location;
}

// glProgramUniform* (OpenGL 4.1+) seteaza valoarea fara sa fie nevoie de Use() inainte.
void Shader::Set(const std::string& name, bool value) const
{
    glProgramUniform1i(program, UniformLocation(name), value ? 1 : 0);
}

void Shader::Set(const std::string& name, int value) const
{
    glProgramUniform1i(program, UniformLocation(name), value);
}

void Shader::Set(const std::string& name, float value) const
{
    glProgramUniform1f(program, UniformLocation(name), value);
}

void Shader::Set(const std::string& name, const glm::vec2& value) const
{
    glProgramUniform2fv(program, UniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::Set(const std::string& name, const glm::vec3& value) const
{
    glProgramUniform3fv(program, UniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::Set(const std::string& name, const glm::vec4& value) const
{
    glProgramUniform4fv(program, UniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::Set(const std::string& name, const glm::mat3& value) const
{
    glProgramUniformMatrix3fv(program, UniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::Set(const std::string& name, const glm::mat4& value) const
{
    glProgramUniformMatrix4fv(program, UniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

} // namespace smmg::gl
