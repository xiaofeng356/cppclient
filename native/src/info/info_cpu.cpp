#include "info.hpp"
#include <fstream>
#include <string>
#include <thread>
#include <cstring>

namespace hv {

CpuInfo gatherCpuInfo() {
    CpuInfo info{};
    info.cores = 0;
    info.threads = (int)std::thread::hardware_concurrency();

#ifdef __linux__
    std::ifstream f("/proc/cpuinfo");
    std::string line;
    int count = 0;
    while (std::getline(f, line)) {
        if (line.find("model name") != std::string::npos) {
            auto pos = line.find(':');
            if (pos != std::string::npos) info.model = line.substr(pos + 2);
            count++;
        }
        if (line.find("flags") != std::string::npos) {
            auto pos = line.find(':');
            if (pos != std::string::npos) {
                std::string flags = line.substr(pos + 1);
                size_t start = 0, end;
                while ((end = flags.find(' ', start)) != std::string::npos) {
                    info.flags.push_back(flags.substr(start, end - start));
                    start = end + 1;
                }
                if (start < flags.size()) info.flags.push_back(flags.substr(start));
            }
        }
    }
    info.cores = count > 0 ? count : (int)std::thread::hardware_concurrency();

    // CPU frequency
    std::ifstream freq("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq");
    if (freq) { freq >> info.freqMHz; info.freqMHz /= 1000.0; }

    // Governor
    std::ifstream gov("/sys/devices/system/cpu/cpu0/cpufreq/scaling_governor");
    if (gov) std::getline(gov, info.governor);
#endif

#ifdef _WIN32
    info.model = "Windows CPU";
    info.cores = info.threads / 2;
    if (info.cores < 1) info.cores = info.threads;
#endif

    return info;
}

} // namespace hv
