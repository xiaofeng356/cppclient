#include "optimizer.hpp"
#include <fstream>
#include <string>

namespace hv {

static bool writeFile(const std::string& path, const std::string& value) {
    std::ofstream f(path);
    if (!f) return false;
    f << value;
    return f.good();
}

OptimizationResult tuneCpuLatency() {
#ifdef __linux__
    writeFile("/proc/sys/kernel/sched_wakeup_granularity_ns", "1000000");
    writeFile("/proc/sys/kernel/sched_min_granularity_ns", "3000000");
    writeFile("/proc/sys/kernel/sched_latency_ns", "10000000");
    return {true, "scheduler latency tuned"};
#else
    return {true, "CPU tuning N/A"};
#endif
}

} // namespace hv
