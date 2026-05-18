#include "safe.hpp"
#include <cstring>
#include <cstdint>

namespace hv {
namespace safe {

// Validate a pointer is non-null
bool isValidPtr(const void* ptr) {
    return ptr != nullptr;
}

// Validate integer range
bool inRange(int val, int min, int max) {
    return val >= min && val <= max;
}

// Validate double range
bool inRange(double val, double min, double max) {
    return isFinite(val) && val >= min && val <= max;
}

// Validate that a file path is safe (no path traversal)
bool isSafePath(const std::string& path) {
    return !path.empty() && path.find("..") == std::string::npos
        && path.size() < 4096
        && path.find('\0') == std::string::npos;
}

} // namespace safe
} // namespace hv
