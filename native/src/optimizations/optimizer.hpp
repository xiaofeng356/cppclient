#pragma once
#include <string>

namespace hv {

enum class OsType {
    Unknown,
    Windows,
    Linux_Debian,
    Linux_Ubuntu,
    Linux_RedHat,
    Linux_Fedora,
    Linux_Arch,
    macOS
};

struct OptimizationResult {
    bool success;
    std::string message;
};

// OS detection
OsType detectOS();
std::string osName();

// Core optimizations (platform-specific implementations)
OptimizationResult setProcessPriority(int level);
OptimizationResult setCpuAffinity(int coreMask);
OptimizationResult lockMemory(bool enable);
OptimizationResult setIoPriority(bool high);
OptimizationResult setGpuPreference(bool dedicated);
OptimizationResult setPowerScheme(bool performance);
OptimizationResult setNetworkOptimization(bool enable);
OptimizationResult setSchedulerRealtime(bool enable);
OptimizationResult disableCompositing();

// Distro-specific
OptimizationResult applyDebianOptimizations();
OptimizationResult applyRedHatOptimizations();
OptimizationResult applyArchOptimizations();

// Run all
OptimizationResult runAllOptimizations();

// CPU / GPU / Memory extra tuning
OptimizationResult tuneCpuLatency();
OptimizationResult tuneGpuLatency();
OptimizationResult tuneMemoryHugePages();
OptimizationResult tuneIOScheduler();

} // namespace hv
