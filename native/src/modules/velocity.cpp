#include "velocity.hpp"
#include <cmath>
#include <cstring>

namespace hv {

VelocityResult VelocitySolver::solve(float velX, float velY, float velZ,
                                      float horizontal, float vertical,
                                      const char* mode, bool onlyHurt, int hurtTime) {
    VelocityResult result{velX, velY, velZ, false};

    if (onlyHurt && hurtTime <= 0) return result;

    float lenSq = velX * velX + velY * velY + velZ * velZ;
    if (lenSq <= 0.0001f) return result;

    if (std::strcmp(mode, "Cancel") == 0) {
        result.x = 0; result.y = 0; result.z = 0;
        result.modified = true;
    } else if (std::strcmp(mode, "Reduce") == 0) {
        float h = std::fmax(0.0f, std::fmin(1.0f, horizontal / 100.0f));
        float v = std::fmax(0.0f, std::fmin(1.0f, vertical / 100.0f));
        result.x = velX * h;
        result.y = velY * v;
        result.z = velZ * h;
        result.modified = true;
    } else if (std::strcmp(mode, "Push") == 0) {
        float h = std::fmax(0.0f, std::fmin(2.0f, horizontal / 100.0f));
        float v = std::fmax(0.0f, std::fmin(2.0f, vertical / 100.0f));
        result.x = velX * h;
        result.y = velY * v;
        result.z = velZ * h;
        result.modified = true;
    }

    return result;
}

} // namespace hv
