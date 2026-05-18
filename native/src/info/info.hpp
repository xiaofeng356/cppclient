#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <jni.h>

namespace hv {

struct CpuInfo {
    std::string model;
    int cores;
    int threads;
    double freqMHz;
    std::string governor;
    std::vector<std::string> flags;
};

struct MemoryInfo {
    uint64_t totalKB;
    uint64_t freeKB;
    uint64_t swapTotalKB;
    uint64_t swapFreeKB;
    bool hugePagesEnabled;
};

struct GpuInfo {
    std::string renderer;
    std::string vendor;
    std::string driverVersion;
    bool isNvidia;
    bool isAmd;
    bool isIntel;
};

struct DiskInfo {
    std::string mount;
    std::string fsType;
    uint64_t totalGB;
    uint64_t freeGB;
    bool isSsd;
};

struct KernelInfo {
    std::string release;
    std::string version;
    std::string arch;
    bool isRealtime;
    std::string scheduler;
};

struct OsInfo {
    std::string name;
    std::string distroId;
    std::string version;
    bool isDebian;
    bool isRedHat;
    bool isArch;
    bool isWindows;
};

struct ProcessInfo {
    long pid;
    int nice;
    int priority;
    long rssKB;
    long vmSizeKB;
    long fdCount;
    long memlockLimitKB;
};

struct JavaInfo {
    std::string version;
    std::string home;
    long maxMemoryMB;
    long heapUsedMB;
    int availableProcessors;
};

struct SystemReport {
    OsInfo os;
    CpuInfo cpu;
    MemoryInfo memory;
    GpuInfo gpu;
    DiskInfo disk;
    KernelInfo kernel;
    ProcessInfo process;
    JavaInfo java;
};

// Safe read-only gatherers (never crash, never modify system)
OsInfo   gatherOsInfo();
CpuInfo  gatherCpuInfo();
MemoryInfo gatherMemoryInfo();
GpuInfo  gatherGpuInfo();
KernelInfo gatherKernelInfo();
ProcessInfo gatherProcessInfo();
DiskInfo gatherDiskInfo();
JavaInfo gatherJavaInfo(JNIEnv* env);

std::string formatReport(const SystemReport& r);
SystemReport gatherAll();

} // namespace hv
