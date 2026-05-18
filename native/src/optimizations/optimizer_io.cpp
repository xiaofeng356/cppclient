#include "optimizer.hpp"
#ifdef __linux__
#include <fstream>
#include <string>
#endif

namespace hv {

OptimizationResult tuneIOScheduler() {
#ifdef __linux__
    std::ofstream f("/proc/sys/vm/dirty_expire_centisecs");
    if (f) { f << "300"; f.close(); }
    std::ofstream g("/proc/sys/vm/dirty_writeback_centisecs");
    if (g) { g << "100"; g.close(); }
    return {true, "dirty_expire=300, writeback=100"};
#else
    return {true, "I/O tuning N/A"};
#endif
}

} // namespace hv
