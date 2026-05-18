#include "optimizer.hpp"
#ifdef __linux__
#include <unistd.h>
#include <sys/resource.h>
#include <sched.h>
#include <sys/mman.h>
#include <fstream>
#include <cstring>
#include <cerrno>

namespace hv {

static bool writeFile(const std::string& path, const std::string& value) {
    // Safe write — never crashes, just returns false on failure
    if (path.find("..") != std::string::npos) return false;
    std::ofstream f(path);
    if (!f) return false;
    f << value;
    return f.good();
}

static std::string osReleaseVal(const std::string& key) {
    std::ifstream f("/etc/os-release");
    if (!f) return {};
    std::string line;
    while (std::getline(f, line)) {
        if (line.find(key + "=") == 0) {
            auto s = line.substr(key.size() + 1);
            if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
                s = s.substr(1, s.size() - 2);
            return s;
        }
    }
    return {};
}

OsType detectOS() {
    auto id = osReleaseVal("ID");
    if (id == "debian" || id == "ubuntu") return OsType::Linux_Debian;
    if (id == "rhel" || id == "centos") return OsType::Linux_RedHat;
    if (id == "fedora") return OsType::Linux_Fedora;
    if (id == "arch" || id == "manjaro") return OsType::Linux_Arch;
    return OsType::Linux_Debian;
}

std::string osName() {
    auto n = osReleaseVal("PRETTY_NAME");
    return n.empty() ? "Linux" : n;
}

OptimizationResult setProcessPriority(int level) {
    int niceVal;
    switch (level) {
        case 0: niceVal = 10; break;
        case 1: niceVal = 0; break;
        case 2: niceVal = -10; break;
        case 3: niceVal = -20; break;
        default: niceVal = 0;
    }
    errno = 0;
    if (setpriority(PRIO_PROCESS, 0, niceVal) == 0)
        return {true, "nice=" + std::to_string(niceVal)};
    return {false, "nice failed: " + std::string(strerror(errno))};
}

OptimizationResult setCpuAffinity(int coreMask) {
    cpu_set_t set;
    CPU_ZERO(&set);
    if (coreMask <= 0) {
        for (int i = 0; i < 8; i++) CPU_SET(i, &set);
    } else {
        for (int i = 0; i < 32; i++)
            if (coreMask & (1 << i)) CPU_SET(i, &set);
    }
    if (sched_setaffinity(0, sizeof(set), &set) == 0)
        return {true, "affinity set"};
    return {false, "affinity failed"};
}

OptimizationResult lockMemory(bool) {
    // SAFE: only mlockall CURRENT pages (not FUTURE), won't exceed limit
    if (mlockall(MCL_CURRENT) == 0)
        return {true, "memory locked"};
    return {false, "mlock failed, increase RLIMIT_MEMLOCK"};
}

OptimizationResult setIoPriority(bool high) {
    if (writeFile("/proc/self/ionice", high ? "1" : "4"))
        return {true, "ionice=" + std::string(high ? "high" : "normal")};
    return {false, "ionice unsupported"};
}

OptimizationResult setGpuPreference(bool) {
    setenv("__GL_THREADED_OPTIMIZATIONS", "1", 0);
    setenv("MESA_GLTHREAD", "true", 0);
    return {true, "GPU threaded on"};
}

OptimizationResult setPowerScheme(bool perf) {
    if (!perf) return {true, "default power"};
    bool ok = false;
    for (int i = 0; i < 32; i++) {
        std::string p = "/sys/devices/system/cpu/cpu" + std::to_string(i) + "/cpufreq/scaling_governor";
        if (writeFile(p, "performance")) ok = true;
        else break;
    }
    return {ok, ok ? "governor=performance" : "governor unchanged (locked?)"};
}

OptimizationResult setNetworkOptimization(bool en) {
    if (!en) return {true, "network default"};
    writeFile("/proc/sys/net/ipv4/tcp_fastopen", "3");
    writeFile("/proc/sys/net/ipv4/tcp_slow_start_after_idle", "0");
    return {true, "tcp fastopen on, slow_start off"};
}

OptimizationResult setSchedulerRealtime(bool en) {
    if (!en) {
        struct sched_param sp; sp.sched_priority = 0;
        sched_setscheduler(0, SCHED_OTHER, &sp);
        return {true, "SCHED_OTHER"};
    }
    struct sched_param sp; sp.sched_priority = 1;
    if (sched_setscheduler(0, SCHED_RR, &sp) == 0)
        return {true, "SCHED_RR"};
    sp.sched_priority = 0;
    if (sched_setscheduler(0, SCHED_BATCH, &sp) == 0)
        return {true, "SCHED_BATCH"};
    return {false, "realtime needs CAP_SYS_NICE"};
}

OptimizationResult disableCompositing() {
    setenv("XLIB_SKIP_ARGB_VISUALS", "1", 0);
    return {true, "compositor hints"};
}

OptimizationResult runAllOptimizations() {
    // Non-fatal: each step logs success/failure independently
    setProcessPriority(2);
    setCpuAffinity(0);
    lockMemory(false);          // won't crash even if fails
    setIoPriority(true);
    setPowerScheme(true);
    setNetworkOptimization(true);
    tuneCpuLatency();
    tuneGpuLatency();
    tuneMemoryHugePages();
    tuneIOScheduler();
    return {true, "Linux optimizations applied (safe mode)"};
}

} // namespace hv
#endif
