#pragma once
#include <string>

namespace hv {

struct CoordLogEntry {
    double x, y, z;
    float yaw, pitch;
    std::string dimension;
    std::string reason;  // "death", "login", "manual", "tp"
    std::string timestamp;
};

class CoordLogger {
public:
    void setLoggerPath(const std::string& path);

    // Log coords with reason
    bool logCoords(double x, double y, double z, float yaw, float pitch,
                   const std::string& dimension, const std::string& reason);

    // Check conditions and log if applicable
    bool onDeath(double x, double y, double z, float yaw, float pitch,
                 const std::string& dimension);
    bool onLogin(double x, double y, double z, float yaw, float pitch,
                 const std::string& dimension);
    bool onTeleport(double x, double y, double z, float yaw, float pitch,
                    const std::string& dimension);

private:
    std::string m_loggerPath;
    std::string m_lastPos;
    bool isSignificantMove(double x, double y, double z);
};

} // namespace hv
