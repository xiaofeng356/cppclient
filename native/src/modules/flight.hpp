#pragma once

namespace hv {

struct FlightResult {
    double velX, velY, velZ;
    bool setVelocity;       // false = use creative mode
    bool creativeFlying;    // set abilities.flying
    float flySpeed;         // set abilities.flySpeed
    bool sendAntiKick;
    double kickY;
    bool resetCounter;      // reset packet counter
};

class FlightSolver {
public:
    FlightResult solve(const char* mode, float speed,
                       double currentX, double currentY, double currentZ,
                       bool jumping, bool sneaking,
                       bool glide, bool antiKick, int packetCounter);
};

} // namespace hv
