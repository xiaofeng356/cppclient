#pragma once
#include "../utils/math_utils.hpp"
#include <vector>
#include <cstring>

namespace hv {

struct KATarget {
    math::Vec3 position;
    float health;
    float distance;
    float hurtTime;
    int entityId;
};

class KillauraSolver {
public:
    int selectTarget(const std::vector<KATarget>& targets, int mode, int sort);
    bool shouldAttack(const math::Vec3& localPos, const math::Vec3& targetPos,
                      double range, float fov);
    math::Angles calculateAngles(const math::Vec3& localPos, const math::Vec3& targetPos,
                                 float currentYaw, float currentPitch, float speed);
};

} // namespace hv
