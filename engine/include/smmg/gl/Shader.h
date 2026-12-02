#pragma once

#include <glm/glm.hpp>

#include <filesystem>
#include <string>
#include <unordered_map>

namespace smmg::gl {

// Program GPU format din vertex shader + fragment shader (+ optional geometry shader).
//
// Clasa detine programul OpenGL: il sterge in destructor si NU poate fi copiata,
// doar mutata (std::move). Transmiteti-o prin referinta: const Shader&.
//
//   gl::Shader shader(paths::Lab("shaders/phong.vert"), paths::Lab("shaders/phong.frag"));
//   shader.Use();
//   shader.Set("model", modelMatrix);
class Shader {
public:
    Shader() = default;
    Shader(std::string vertexPath, std::string fragmentPath, std::string geometryPath = {});
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    void Use() const;
    unsigned int Id() const { return program; }
    bool IsValid() const { return program != 0; }

    // Recompileaza din fisiere. Daca noua versiune nu compileaza, o pastreaza pe cea veche.
    bool Reload();
    // Reincarca toate shaderele existente (apelata de Application la tasta F5).
    static void ReloadAll();

    void Set(const std::string& name, bool value) const;
    void Set(const std::string& name, int value) const;
    void Set(const std::string& name, float value) const;
    void Set(const std::string& name, const glm::vec2& value) const;
    void Set(const std::string& name, const glm::vec3& value) const;
    void Set(const std::string& name, const glm::vec4& value) const;
    void Set(const std::string& name, const glm::mat3& value) const;
    void Set(const std::string& name, const glm::mat4& value) const;

    // Locatia unei variabile uniforme (-1 daca nu exista sau a fost eliminata de compilator).
    int UniformLocation(const std::string& name) const;

private:
    unsigned int Build() const;
    void Register();
    void Unregister();

    unsigned int program = 0;
    std::string vertexPath;
    std::string fragmentPath;
    std::string geometryPath;
    mutable std::unordered_map<std::string, int> uniformCache;
};

} // namespace smmg::gl
