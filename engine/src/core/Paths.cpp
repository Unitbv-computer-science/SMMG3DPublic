#include "smmg/core/Paths.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace smmg::paths {

std::string ReadTextFile(const std::string& path)
{
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file) {
        throw std::runtime_error("Nu pot deschide fisierul: " + path);
    }
    std::ostringstream content;
    content << file.rdbuf();
    return content.str();
}

} // namespace smmg::paths
