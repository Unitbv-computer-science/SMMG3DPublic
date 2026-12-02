#pragma once

#include <filesystem>
#include <string>

namespace smmg::paths {

// Calea catre un fisier din folderul comun "resources" (texturi, modele, shadere comune).
// Exemplu: smmg::paths::Resource("textures/container.jpg")
inline std::string Resource(const std::string& relative)
{
    return (std::filesystem::path(SMMG_RESOURCE_DIR) / relative).string();
}

#ifdef SMMG_LAB_DIR
// Calea catre un fisier din folderul laboratorului curent.
// Exemplu: smmg::paths::Lab("shaders/triangle.vert")
inline std::string Lab(const std::string& relative)
{
    return (std::filesystem::path(SMMG_LAB_DIR) / relative).string();
}
#endif

// Citeste un fisier text intreg. Arunca std::runtime_error daca nu exista.
std::string ReadTextFile(const std::string& path);

} // namespace smmg::paths
