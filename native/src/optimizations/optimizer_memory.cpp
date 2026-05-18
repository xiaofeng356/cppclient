#include "optimizer.hpp"
#ifdef __linux__
#include <fstream>
#include <string>
#endif

namespace hv {

OptimizationResult tuneMemoryHugePages() {
#ifdef __linux__
    std::ofstream f("/proc/sys/vm/max_map_count");
    if (f) { f << "1048576"; f.close(); }
    std::ofstream g("/proc/sys/vm/swappiness");
    if (g) { g << "5"; g.close(); }
    return {true, "vm.max_map_count=1M, swappiness=5"};
#else
    return {true, "Memory tuning N/A"};
#endif
}

} // namespace hv
