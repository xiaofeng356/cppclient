#include "aimbot.hpp"

namespace hv {

math::Angles AimbotSolver::calculateAimAngles(
    const math::Vec3& localPos,
    const math::Vec3& targetPos,
    float currentYaw, float currentPitch,
    float aimSpeed, float aimFov
) {
    math::Angles targetAngles = math::vec3ToAngles(localPos, targetPos);
    math::Angles currentAngles(currentYaw, currentPitch);

    float dist = targetAngles.distanceTo(currentAngles);
    if (dist > aimFov) {
        return currentAngles;
    }

    return smoothAngles(currentAngles, targetAngles, aimSpeed);
}

bool AimbotSolver::shouldAttack(
    const math::Vec3& localPos,
    const math::Vec3& targetPos,
    double range, float fov
) {
    math::Vec3 delta = targetPos - localPos;
    double distSq = delta.lengthSq();

    if (distSq > range * range) return false;

    math::Angles targetAngles = math::vec3ToAngles(localPos, targetPos);
    math::Vec3 lookDir = math::anglesToVec3(targetAngles);
    math::Vec3 toTarget = delta.normalized();

    double dot = lookDir.dot(toTarget);
    float angle = std::acos(std::clamp(dot, -1.0, 1.0)) * math::RAD2DEG;

    return angle <= fov;
}

math::Angles AimbotSolver::smoothAngles(
    const math::Angles& current,
    const math::Angles& target,
    float speed
) {
    math::Angles result;

    float dyaw = target.yaw - current.yaw;
    while (dyaw > 180.0f) dyaw -= 360.0f;
    while (dyaw < -180.0f) dyaw += 360.0f;

    float dpitch = target.pitch - current.pitch;

    float step = speed / 10.0f;
    float maxStep = std::sqrt(dyaw*dyaw + dpitch*dpitch);

    if (step > maxStep) step = maxStep;
    if (maxStep < 0.1f) {
        result.yaw = target.yaw;
        result.pitch = target.pitch;
        return result;
    }

    float factor = step / maxStep;
    result.yaw = current.yaw + dyaw * factor;
    result.pitch = current.pitch + dpitch * factor;

    return result.normalized();
}

} // namespace hv
