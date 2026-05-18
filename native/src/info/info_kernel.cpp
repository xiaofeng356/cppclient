#include "info.hpp"
#include <fstream>
#include <string>
#include <cstring>
#ifdef __linux__
#include <sys/utsname.h>
#endif

namespace hv {

KernelInfo gatherKernelInfo() {
    KernelInfo info{};

#ifdef __linux__
    struct utsname uts;
    if (uname(&uts) == 0) {
        info.release = uts.release;
        info.version = uts.version;
        info.arch = uts.machine;
    }

    // Check for RT kernel
    std::ifstream rt("/sys/kernel/realtime");
    if (rt) { std::string val; std::getline(rt, val); info.isRealtime = (val == "1"); }
    if (!info.isRealtime && info.release.find("-rt") != std::string::npos) info.isRealtime = true;

    // Process scheduler
    std::ifstream sched("/proc/self/sched");
    if (sched) {
        std::string line;
        while (std::getline(sched, line)) {
            if (line.find("policy") != std::string::npos) {
                auto pos = line.find(':');
                if (pos != std::string::npos) info.scheduler = line.substr(pos + 2);
                break;
            }
        }
    }
    if (info.scheduler.empty()) {
        std::ifstream ss("/proc/self/stat");
        if (ss) {
            std::string stat;
            std::getline(ss, stat);
            // policy is field 41 in /proc/self/stat
            int field = 0, policy = 0;
            for (char c : stat) {
                if (c == ' ') field++;
                else if (field == 40 && c >= '0' && c <= '9') { policy = policy * 10 + (c - '0'); }
            }
            switch (policy) {
                case 0: info.scheduler = "SCHED_OTHER"; break;
                case 1: info.scheduler = "SCHED_FIFO"; break;
                case 2: info.scheduler = "SCHED_RR"; break;
                case 3: info.scheduler = "SCHED_BATCH"; break;
                case 5: info.scheduler = "SCHED_IDLE"; break;
                default: info.scheduler = "SCHED_OTHER";
            }
        }
    }
#endif

#ifdef _WIN32
    info.release = "Windows NT";
    info.arch = "x86_64";
#endif

    return info;
}

} // namespace hv
