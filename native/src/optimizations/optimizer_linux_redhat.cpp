#include "optimizer.hpp"
#ifdef __linux__
#include <unistd.h>

namespace hv {

OptimizationResult applyRedHatOptimizations() {
    if (access("/usr/sbin/tuned-adm", F_OK) == 0)
        system("tuned-adm profile latency-performance 2>/dev/null || true");

    if (access("/usr/bin/gamemoderun", F_OK) == 0)
        setenv("GAMEMODE_AUTODETECT", "1", 0);

    return {true, "RedHat: tuned, gamemode"};
}

} // namespace hv
#endif
