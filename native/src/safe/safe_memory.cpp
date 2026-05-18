#include "safe.hpp"
#include <cstring>
#include <algorithm>

namespace hv {
namespace safe {

bool memcpySafe(void* dst, size_t dstSize, const void* src, size_t srcSize) {
    if (!dst || !src || dstSize == 0 || srcSize == 0) return false;
    size_t copySize = std::min(dstSize, srcSize);
    std::memcpy(dst, src, copySize);
    return true;
}

} // namespace safe
} // namespace hv
