#include "safe.hpp"
#include <algorithm>
#include <cstring>

namespace hv {
namespace safe {

std::string sanitize(const std::string& input, size_t maxLen) {
    std::string result;
    result.reserve(std::min(input.size(), maxLen));
    for (char c : input) {
        if (c >= 32 && c <= 126) result += c;
        if (result.size() >= maxLen) break;
    }
    return result;
}

} // namespace safe
} // namespace hv
