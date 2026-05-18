#include "flight.hpp"
#include <cmath>
#include <cstring>

namespace hv {

FlightResult FlightSolver::solve(const char* mode, float speed,
                                  double, double, double,
                                  bool jumping, bool sneaking,
                                  bool glide, bool antiKick, int packetCounter) {
    FlightResult result{0, 0, 0, false, false, 0, false, 0, false};

    if (std::strcmp(mode, "Creative") == 0) {
        result.creativeFlying = true;
        result.flySpeed = speed * 0.05f;
        result.setVelocity = false;
        return result;
    }

    result.creativeFlying = false;
    result.setVelocity = true;

    double spd = static_cast<double>(speed);

    // Motion calculation
    double mx = 0, my = 0, mz = 0;
    mx *= 0.9; mz *= 0.9;
    if (glide && !jumping && !sneaking) my = -0.05;
    if (jumping) my = spd * 0.75;
    if (sneaking) my = -spd * 0.75;

    result.velX = mx;
    result.velY = my;
    result.velZ = mz;

    // Anti-kick
    if (antiKick && packetCounter >= 20) {
        result.sendAntiKick = true;
        result.kickY = -0.03;
        result.resetCounter = true;
    }

    return result;
}

} // namespace hv
