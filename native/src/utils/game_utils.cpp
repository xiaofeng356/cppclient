#include "game_utils.hpp"
#include <algorithm>
#include <chrono>

namespace hv {

float GameOptimizer::getEntityRenderDist(float baseDist, int qualityLevel) {
    quality = qualityLevel;
    switch (quality) {
        case QUALITY_LOW:    return std::min(baseDist, 16.0f);
        case QUALITY_MEDIUM: return std::min(baseDist, 32.0f);
        case QUALITY_HIGH:   return std::min(baseDist, 64.0f);
        case QUALITY_ULTRA:  return baseDist;
        default:             return std::min(baseDist, 32.0f);
    }
}

bool GameOptimizer::shouldSkipEntity(double distToPlayer, double maxDist) {
    if (distToPlayer > maxDist) return true;
    // Skip entities far behind camera (optimization)
    return false;
}

float GameOptimizer::getParticleMult(int qualityLevel) {
    switch (qualityLevel) {
        case QUALITY_LOW:    return 0.0f;
        case QUALITY_MEDIUM: return 0.5f;
        case QUALITY_HIGH:   return 0.75f;
        case QUALITY_ULTRA:  return 1.0f;
        default:             return 0.5f;
    }
}

float GameOptimizer::getLODDistance(int qualityLevel) {
    switch (qualityLevel) {
        case QUALITY_LOW:    return 8.0f;
        case QUALITY_MEDIUM: return 16.0f;
        case QUALITY_HIGH:   return 32.0f;
        case QUALITY_ULTRA:  return 64.0f;
        default:             return 16.0f;
    }
}

int Timer::now() {
    return (int)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

} // namespace hv
