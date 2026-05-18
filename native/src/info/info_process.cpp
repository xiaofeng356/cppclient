#include "info.hpp"
#include <fstream>
#include <string>
#include <cstring>
#ifdef __linux__
#include <unistd.h>
#include <sys/resource.h>
#endif
#ifdef _WIN32
#include <windows.h>
#endif

namespace hv {

ProcessInfo gatherProcessInfo() {
    ProcessInfo info{};

#ifdef _WIN32
    info.pid = GetCurrentProcessId();
#endif

#ifdef __linux__
    info.pid = (long)getpid();
    errno = 0; info.nice = getpriority(PRIO_PROCESS, 0);
    if (errno) info.nice = 0;

    std::ifstream f("/proc/self/status");
    std::string line;
    while (std::getline(f, line)) {
        if (line.find("VmRSS:") == 0) sscanf(line.c_str(), "VmRSS: %ld kB", &info.rssKB);
        if (line.find("VmSize:") == 0) sscanf(line.c_str(), "VmSize: %ld kB", &info.vmSizeKB);
        if (line.find("FDSize:") == 0) sscanf(line.c_str(), "FDSize: %ld", &info.fdCount);
    }

    struct rlimit rl;
    if (getrlimit(RLIMIT_MEMLOCK, &rl) == 0) {
        info.memlockLimitKB = (rl.rlim_cur == RLIM_INFINITY) ? -1 : (long)(rl.rlim_cur / 1024);
    }
#endif

    return info;
}

} // namespace hv
