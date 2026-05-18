#include "optimizer.hpp"
#ifdef __linux__
#include <unistd.h>

namespace hv {

OptimizationResult applyArchOptimizations() {
    if (access("/usr/bin/gamemoderun", F_OK) == 0)
        setenv("GAMEMODE_AUTODETECT", "1", 0);

    if (access("/usr/sbin/irqbalance", F_OK) == 0)
        system("irqbalance --oneshot 2>/dev/null || true");

    return {true, "Arch: gamemode, irqbalance"};
}

} // namespace hv
#endif
