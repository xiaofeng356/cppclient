#include "optimizer.hpp"
#ifdef __linux__
#include <unistd.h>

namespace hv {

OptimizationResult applyDebianOptimizations() {
    if (access("/usr/bin/gamemoderun", F_OK) == 0)
        setenv("GAMEMODE_AUTODETECT", "1", 0);

    // Safe background service hints (won't crash, just logs)
    if (access("/usr/bin/systemctl", F_OK) == 0) {
        system("systemctl --user stop evolution-data-server 2>/dev/null || true");
        system("systemctl --user stop tracker-store 2>/dev/null || true");
    }

    return {true, "Debian: gamemode, background services stopped"};
}

} // namespace hv
#endif
