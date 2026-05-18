#include "safe.hpp"
#include <cmath>
#include <algorithm>
#include <cstring>

namespace hv {
namespace safe {

float clamp(float v, float minVal, float maxVal) {
    if (!isFinite(v)) v = 0.0f;
    return std::max(minVal, std::min(maxVal, v));
}

double clamp(double v, double minVal, double maxVal) {
    if (!isFinite(v)) v = 0.0;
    return std::max(minVal, std::min(maxVal, v));
}

bool isFinite(float v) {
    return std::isfinite(v) != 0;
}

bool isFinite(double v) {
    return std::isfinite(v) != 0;
}

void normalizeAngles(float& yaw, float& pitch) {
    while (yaw > 180.0f) yaw -= 360.0f;
    while (yaw < -180.0f) yaw += 360.0f;
    pitch = std::max(-90.0f, std::min(90.0f, pitch));
    if (!isFinite(yaw)) yaw = 0.0f;
    if (!isFinite(pitch)) pitch = 0.0f;
}

} // namespace safe
} // namespace hv
