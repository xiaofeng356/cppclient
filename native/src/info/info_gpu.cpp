#include "info.hpp"
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>

namespace hv {

GpuInfo gatherGpuInfo() {
    GpuInfo info{};

#ifdef __linux__
    // Try glxinfo (safe popen)
    FILE* pipe = popen("glxinfo -B 2>/dev/null | grep -E 'OpenGL renderer|OpenGL vendor|OpenGL version'", "r");
    if (pipe) {
        char buf[256];
        while (fgets(buf, sizeof(buf), pipe)) {
            std::string line(buf);
            auto pos = line.find(':');
            if (pos == std::string::npos) continue;
            std::string val = line.substr(pos + 2);
            while (!val.empty() && (val.back() == '\n' || val.back() == ' ')) val.pop_back();

            if (line.find("OpenGL renderer") != std::string::npos) info.renderer = val;
            else if (line.find("OpenGL vendor") != std::string::npos) info.vendor = val;
            else if (line.find("OpenGL version") != std::string::npos) info.driverVersion = val;
        }
        pclose(pipe);
    }

    if (!info.vendor.empty()) {
        info.isNvidia = (info.vendor.find("NVIDIA") != std::string::npos);
        info.isAmd = (info.vendor.find("AMD") != std::string::npos);
        info.isIntel = (info.vendor.find("Intel") != std::string::npos);
    }

    // Fallback: read PCI vendor
    if (info.vendor.empty()) {
        std::ifstream pci("/sys/class/drm/card0/device/vendor");
        if (pci) {
            std::string vid; std::getline(pci, vid);
            if (vid.find("10de") != std::string::npos) { info.vendor = "NVIDIA"; info.isNvidia = true; }
            else if (vid.find("1002") != std::string::npos) { info.vendor = "AMD"; info.isAmd = true; }
            else if (vid.find("8086") != std::string::npos) { info.vendor = "Intel"; info.isIntel = true; }
        }
    }
#endif

#ifdef _WIN32
    info.vendor = "Windows";
#endif

    return info;
}

} // namespace hv
