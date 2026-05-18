#pragma once
#include "../utils/math_utils.hpp"
#include <vector>

namespace hv {

struct TargetInfo {
    math::Vec3 position;
    math::Vec3 velocity;
    float health;
    float distance;
};

class AimbotSolver {
public:
    math::Angles calculateAimAngles(
        const math::Vec3& localPos,
        const math::Vec3& targetPos,
        float currentYaw, float currentPitch,
        float aimSpeed, float aimFov
    );

    bool shouldAttack(
        const math::Vec3& localPos,
        const math::Vec3& targetPos,
        double range, float fov
    );

    math::Angles smoothAngles(
        const math::Angles& current,
        const math::Angles& target,
        float speed
    );
};

} // namespace hv
