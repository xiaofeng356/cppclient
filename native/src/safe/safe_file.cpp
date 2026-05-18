#include "safe.hpp"
#include <fstream>
#include <vector>
#include <cstring>

namespace hv {
namespace safe {

std::string readFile(const std::string& path) {
    if (path.empty() || path.find("..") != std::string::npos) return {};
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) return {};
    std::streamsize size = f.tellg();
    if (size <= 0 || size > 1024 * 1024) return {}; // max 1MB
    f.seekg(0);
    std::string content((std::istreambuf_iterator<char>(f)), {});
    return content;
}

bool writeFile(const std::string& path, const std::string& content) {
    if (path.empty() || path.find("..") != std::string::npos) return false;
    if (content.size() > 1024 * 1024) return false; // max 1MB
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;
    f.write(content.data(), content.size());
    return f.good();
}

} // namespace safe
} // namespace hv
