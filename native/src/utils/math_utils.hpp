#pragma once
#include <cmath>
#include <vector>
#include <algorithm>

namespace math {

constexpr float PI = 3.14159265358979323846f;
constexpr float DEG2RAD = PI / 180.0f;
constexpr float RAD2DEG = 180.0f / PI;

struct Vec3 {
    double x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(double x, double y, double z) : x(x), y(y), z(z) {}

    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator*(double s) const { return {x * s, y * s, z * s}; }

    double length() const { return std::sqrt(x*x + y*y + z*z); }
    double lengthSq() const { return x*x + y*y + z*z; }

    Vec3 normalized() const {
        double len = length();
        if (len < 1e-10) return {0, 0, 0};
        return {x / len, y / len, z / len};
    }

    double dot(const Vec3& o) const { return x*o.x + y*o.y + z*o.z; }
};

struct Angles {
    float yaw;
    float pitch;

    Angles() : yaw(0), pitch(0) {}
    Angles(float yaw, float pitch) : yaw(yaw), pitch(pitch) {}

    Angles normalized() const {
        Angles a = *this;
        while (a.yaw > 180.0f) a.yaw -= 360.0f;
        while (a.yaw < -180.0f) a.yaw += 360.0f;
        a.pitch = std::clamp(a.pitch, -90.0f, 90.0f);
        return a;
    }

    float distanceTo(const Angles& o) const {
        float dyaw = yaw - o.yaw;
        float dpitch = pitch - o.pitch;
        while (dyaw > 180.0f) dyaw -= 360.0f;
        while (dyaw < -180.0f) dyaw += 360.0f;
        return std::sqrt(dyaw*dyaw + dpitch*dpitch);
    }
};

inline Angles vec3ToAngles(const Vec3& from, const Vec3& to) {
    Vec3 delta = to - from;
    float distance = std::sqrt(delta.x*delta.x + delta.z*delta.z);
    Angles angles;
    angles.yaw = std::atan2(delta.z, delta.x) * RAD2DEG - 90.0f;
    angles.pitch = -std::atan2(delta.y, distance) * RAD2DEG;
    return angles.normalized();
}

inline Vec3 anglesToVec3(const Angles& angles) {
    float yaw = angles.yaw * DEG2RAD;
    float pitch = angles.pitch * DEG2RAD;
    return {
        std::cos(pitch) * std::cos(yaw),
        std::sin(pitch),
        std::cos(pitch) * std::sin(yaw)
    };
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float clamp(float val, float min, float max) {
    return std::clamp(val, min, max);
}

} // namespace math
