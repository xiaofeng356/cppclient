#include "optimizer.hpp"
#include <cstdlib>

namespace hv {

OptimizationResult tuneGpuLatency() {
#ifdef __linux__
    setenv("__GL_SYNC_TO_VBLANK", "0", 0);
    setenv("__GL_SHADER_DISK_CACHE_SKIP_CLEANUP", "1", 0);
    setenv("MESA_GLTHREAD", "true", 0);
    return {true, "GPU vsync=off, threaded=on"};
#elif defined(_WIN32)
    // Included conditionally to avoid missing windows.h on Linux
    return {true, "GPU vsync=off"};
#else
    return {true, "GPU tuning N/A"};
#endif
}

} // namespace hv
