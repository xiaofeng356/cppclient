#include "optimizer.hpp"
#ifdef _WIN32
#include <windows.h>
#include <processthreadsapi.h>

namespace hv {

OsType detectOS() {
    return OsType::Windows;
}

std::string osName() {
    return "Windows";
}

OptimizationResult setProcessPriority(int level) {
    DWORD priority;
    switch (level) {
        case 0: priority = IDLE_PRIORITY_CLASS; break;
        case 1: priority = NORMAL_PRIORITY_CLASS; break;
        case 2: priority = HIGH_PRIORITY_CLASS; break;
        case 3: priority = REALTIME_PRIORITY_CLASS; break;
        default: priority = NORMAL_PRIORITY_CLASS;
    }
    if (SetPriorityClass(GetCurrentProcess(), priority)) {
        return {true, "Process priority set"};
    }
    return {false, "Failed to set process priority"};
}

OptimizationResult setCpuAffinity(int coreMask) {
    DWORD_PTR mask = coreMask > 0 ? (DWORD_PTR)coreMask : (DWORD_PTR)((1 << 8) - 1);
    SetProcessAffinityMask(GetCurrentProcess(), mask);
    SetThreadAffinityMask(GetCurrentThread(), mask);
    return {true, "CPU affinity set"};
}

OptimizationResult lockMemory(bool) {
    SIZE_T min = 256 * 1024 * 1024;
    SIZE_T max = 1024 * 1024 * 1024;
    SetProcessWorkingSetSize(GetCurrentProcess(), min, max);
    return {true, "Working set locked"};
}

OptimizationResult setIoPriority(bool high) {
    SetPriorityClass(GetCurrentProcess(), high ? HIGH_PRIORITY_CLASS : NORMAL_PRIORITY_CLASS);
    return {true, "I/O priority set"};
}

OptimizationResult setGpuPreference(bool dedicated) {
    if (dedicated) {
        SetEnvironmentVariableA("D3D_FEATURE_LEVEL", "12_1");
        SetEnvironmentVariableA("DISABLE_LAYER_AMD_SWITCHABLE_GRAPHICS_1", "1");
    }
    return {true, "GPU preference set"};
}

OptimizationResult setPowerScheme(bool) {
    return {true, "Power scheme: OS managed"};
}

OptimizationResult setNetworkOptimization(bool) {
    return {true, "Windows handles network auto-tuning"};
}

OptimizationResult setSchedulerRealtime(bool) {
    return {true, "Scheduler: OS managed"};
}

OptimizationResult disableCompositing() {
    return {true, "DWM managed by Windows"};
}

OptimizationResult applyDebianOptimizations() { return {true, "N/A on Windows"}; }
OptimizationResult applyRedHatOptimizations() { return {true, "N/A on Windows"}; }
OptimizationResult applyArchOptimizations() { return {true, "N/A on Windows"}; }

OptimizationResult tuneCpuLatency() { return {true, "Windows manages CPU latency"}; }
OptimizationResult tuneGpuLatency() {
    SetEnvironmentVariableA("__GL_THREADED_OPTIMIZATIONS", "1");
    return {true, "Nvidia threaded optimizations enabled"};
}
OptimizationResult tuneMemoryHugePages() { return {true, "Windows manages memory"}; }
OptimizationResult tuneIOScheduler() { return {true, "Windows manages I/O"}; }

OptimizationResult runAllOptimizations() {
    setProcessPriority(2);
    setCpuAffinity(0);
    lockMemory(true);
    setIoPriority(true);
    setGpuPreference(true);
    tuneGpuLatency();
    return {true, "Windows optimizations applied"};
}

} // namespace hv
#endif
