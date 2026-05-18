#include "coordlogger.hpp"
#include "../main/file_util.hpp"
#include <sstream>
#include <cmath>

namespace hv {

void CoordLogger::setLoggerPath(const std::string& path) {
    m_loggerPath = path;
}

bool CoordLogger::logCoords(double x, double y, double z, float yaw, float pitch,
                             const std::string& dimension, const std::string& reason) {
    if (m_loggerPath.empty()) return false;

    std::string logFile = m_loggerPath + "/coords.log";
    std::ostringstream entry;
    entry << timestamp() << " [" << reason << "] "
          << "X=" << (int)x << " Y=" << (int)y << " Z=" << (int)z
          << " Yaw=" << (int)yaw << " Pitch=" << (int)pitch
          << " [" << dimension << "]\n";

    bool ok = appendToFile(logFile, entry.str());

    // Also save current position
    std::ostringstream pos;
    pos << x << "," << y << "," << z;
    m_lastPos = pos.str();

    return ok;
}

bool CoordLogger::onDeath(double x, double y, double z, float yaw, float pitch,
                           const std::string& dimension) {
    return logCoords(x, y, z, yaw, pitch, dimension, "death");
}

bool CoordLogger::onLogin(double x, double y, double z, float yaw, float pitch,
                           const std::string& dimension) {
    return logCoords(x, y, z, yaw, pitch, dimension, "login");
}

bool CoordLogger::onTeleport(double x, double y, double z, float yaw, float pitch,
                              const std::string& dimension) {
    if (!isSignificantMove(x, y, z)) return false;
    return logCoords(x, y, z, yaw, pitch, dimension, "tp");
}

bool CoordLogger::isSignificantMove(double x, double y, double z) {
    if (m_lastPos.empty()) return true;
    double lx, ly, lz;
    sscanf(m_lastPos.c_str(), "%lf,%lf,%lf", &lx, &ly, &lz);
    double dx = x - lx, dy = y - ly, dz = z - lz;
    return (dx * dx + dy * dy + dz * dz) > 100.0;  // > 10 blocks
}

} // namespace hv
