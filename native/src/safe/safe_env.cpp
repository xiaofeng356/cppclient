#include "safe.hpp"
#include <cstdlib>
#include <cstring>

namespace hv {
namespace safe {

std::string getEnv(const std::string& name) {
    if (name.empty()) return {};
    const char* val = std::getenv(name.c_str());
    return val ? std::string(val) : std::string();
}

bool setEnv(const std::string& name, const std::string& value) {
    if (name.empty()) return false;
#ifdef _WIN32
    return (SetEnvironmentVariableA(name.c_str(), value.c_str()) != 0);
#else
    return (setenv(name.c_str(), value.c_str(), 1) == 0);
#endif
}

} // namespace safe
} // namespace hv
