#include "info.hpp"
#include <fstream>
#include <string>
#include <cstring>

namespace hv {

OsInfo gatherOsInfo() {
    OsInfo info{};
    info.isWindows = false;
    info.isDebian = false;
    info.isRedHat = false;
    info.isArch = false;

#ifdef _WIN32
    info.name = "Windows";
    info.isWindows = true;
    return info;
#endif

#ifdef __linux__
    std::ifstream f("/etc/os-release");
    std::string line;
    while (std::getline(f, line)) {
        if (line.find("PRETTY_NAME=") == 0) {
            info.name = line.substr(12);
            if (info.name.size() >= 2 && info.name.front() == '"' && info.name.back() == '"')
                info.name = info.name.substr(1, info.name.size() - 2);
        }
        if (line.find("ID=") == 0) {
            info.distroId = line.substr(3);
        }
        if (line.find("VERSION_ID=") == 0) {
            info.version = line.substr(11);
            if (info.version.size() >= 2 && info.version.front() == '"' && info.version.back() == '"')
                info.version = info.version.substr(1, info.version.size() - 2);
        }
    }
    if (info.distroId.find("debian") != std::string::npos || info.distroId.find("ubuntu") != std::string::npos)
        info.isDebian = true;
    else if (info.distroId.find("rhel") != std::string::npos || info.distroId.find("centos") != std::string::npos || info.distroId.find("fedora") != std::string::npos)
        info.isRedHat = true;
    else if (info.distroId.find("arch") != std::string::npos || info.distroId.find("manjaro") != std::string::npos)
        info.isArch = true;
#endif

    if (info.name.empty()) info.name = "Unknown";
    return info;
}

} // namespace hv
