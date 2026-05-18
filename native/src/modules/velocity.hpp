#pragma once

namespace hv {

struct VelocityResult {
    float x, y, z;
    bool modified;
};

class VelocitySolver {
public:
    VelocityResult solve(float velX, float velY, float velZ,
                         float horizontal, float vertical,
                         const char* mode, bool onlyHurt, int hurtTime);
};

} // namespace hv
