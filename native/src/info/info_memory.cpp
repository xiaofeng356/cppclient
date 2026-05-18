#include "info.hpp"
#include <fstream>
#include <string>
#include <cstring>
#ifdef _WIN32
#include <windows.h>
#endif

namespace hv {

MemoryInfo gatherMemoryInfo() {
    MemoryInfo info{};

#ifdef __linux__
    std::ifstream f("/proc/meminfo");
    std::string line;
    while (std::getline(f, line)) {
        if (line.find("MemTotal:") == 0) sscanf(line.c_str(), "MemTotal: %lu kB", &info.totalKB);
        if (line.find("MemFree:") == 0) sscanf(line.c_str(), "MemFree: %lu kB", &info.freeKB);
        if (line.find("SwapTotal:") == 0) sscanf(line.c_str(), "SwapTotal: %lu kB", &info.swapTotalKB);
        if (line.find("SwapFree:") == 0) sscanf(line.c_str(), "SwapFree: %lu kB", &info.swapFreeKB);
    }
    std::ifstream thp("/sys/kernel/mm/transparent_hugepage/enabled");
    if (thp) {
        std::string hp; std::getline(thp, hp);
        info.hugePagesEnabled = (hp.find("[always]") != std::string::npos);
    }
#endif

#ifdef _WIN32
    MEMORYSTATUSEX ms;
    ms.dwLength = sizeof(ms);
    if (GlobalMemoryStatusEx(&ms)) {
        info.totalKB = ms.ullTotalPhys / 1024;
        info.freeKB = ms.ullAvailPhys / 1024;
    }
#endif

    return info;
}

} // namespace hv
