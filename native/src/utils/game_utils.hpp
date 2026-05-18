#pragma once
#include <cstdint>

namespace hv {

class GameOptimizer {
public:
    // Reduce entity render distance for performance
    float getEntityRenderDist(float baseDist, int quality);
    // Skip entity updates beyond range
    bool shouldSkipEntity(double distToPlayer, double maxDist);
    // Particle reduction multiplier
    float getParticleMult(int particleQuality);
    // LOD distance for block rendering
    float getLODDistance(int quality);

    static constexpr int QUALITY_LOW = 0;
    static constexpr int QUALITY_MEDIUM = 1;
    static constexpr int QUALITY_HIGH = 2;
    static constexpr int QUALITY_ULTRA = 3;

private:
    int quality = QUALITY_MEDIUM;
};

class Timer {
public:
    Timer() : lastTime(0) {}
    void reset() { lastTime = now(); }
    bool hasElapsed(int ms) { return (now() - lastTime) >= ms; }
    int elapsed() { return now() - lastTime; }

private:
    int lastTime;
    static int now();
};

} // namespace hv
