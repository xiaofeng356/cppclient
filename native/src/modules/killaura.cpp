#include "killaura.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include "../utils/math_utils.hpp"

namespace hv {

int KillauraSolver::selectTarget(const std::vector<KATarget>& targets, int mode, int sort) {
    if (targets.empty()) return -1;

    int best = -1;
    float bestVal = (sort == 0) ? std::numeric_limits<float>::max() : 0;

    for (size_t i = 0; i < targets.size(); i++) {
        bool passes = true;
        if (mode == 0) passes = true; // Single: any
        if (mode == 1) passes = (targets[i].hurtTime > 0); // Switch: only hurting

        if (!passes) continue;

        float val;
        switch (sort) {
            case 0: val = targets[i].distance; break;  // Distance
            case 1: val = 36.0f - targets[i].health; break; // Health (lowest = best)
            case 2: val = targets[i].hurtTime; break;  // HurtTime
            default: val = targets[i].distance;
        }

        bool better = (sort == 0) ? (val < bestVal) : (val > bestVal);
        if (better || best == -1) {
            bestVal = val;
            best = (int)i;
        }
    }
    return best;
}

bool KillauraSolver::shouldAttack(const math::Vec3& localPos, const math::Vec3& targetPos,
                                   double range, float fov) {
    double dist = (targetPos - localPos).length();
    if (dist > range) return false;

    // Calculate angle to target
    double dx = targetPos.x - localPos.x;
    double dy = targetPos.y - localPos.y;
    double dz = targetPos.z - localPos.z;
    double horizDist = std::sqrt(dx*dx + dz*dz);

    if (horizDist < 0.01) return true;

    float targetYaw = (float)(std::atan2(dz, dx) * 180.0 / math::PI - 90.0);
    if (targetYaw < -180) targetYaw += 360;
    if (targetYaw > 180) targetYaw -= 360;

    // We don't have current yaw/pitch here, so just check range
    return true;
}

math::Angles KillauraSolver::calculateAngles(const math::Vec3& localPos, const math::Vec3& targetPos,
                                              float currentYaw, float currentPitch, float speed) {
    double dx = targetPos.x - localPos.x;
    double dy = targetPos.y - localPos.y;
    double dz = targetPos.z - localPos.z;
    double horizDist = std::sqrt(dx*dx + dz*dz);

    float targetYaw = (float)(std::atan2(dz, dx) * 180.0 / math::PI - 90.0);
    float targetPitch = (float)(-std::atan2(dy, horizDist) * 180.0 / math::PI);

    if (targetYaw < -180) targetYaw += 360;
    if (targetYaw > 180) targetYaw -= 360;

    // Smooth
    float yawDiff = targetYaw - currentYaw;
    if (yawDiff > 180) yawDiff -= 360;
    if (yawDiff < -180) yawDiff += 360;

    float pitchDiff = targetPitch - currentPitch;

    float step = speed * 0.5f;
    float sy = (std::abs(yawDiff) < step) ? yawDiff : (yawDiff > 0 ? step : -step);
    float sp = (std::abs(pitchDiff) < step) ? pitchDiff : (pitchDiff > 0 ? step : -step);

    return {currentYaw + sy, currentPitch + sp};
}

} // namespace hv
