#include "info.hpp"
#include <sstream>
#include <cstring>

namespace hv {

SystemReport gatherAll() {
    SystemReport r{};
    r.os = gatherOsInfo();
    r.cpu = gatherCpuInfo();
    r.memory = gatherMemoryInfo();
    r.gpu = gatherGpuInfo();
    r.kernel = gatherKernelInfo();
    r.process = gatherProcessInfo();
    r.disk = gatherDiskInfo();
    return r;
}

std::string formatReport(const SystemReport& r) {
    std::ostringstream out;

    out << "===== System Report =====" << "\n";

    out << "OS: " << r.os.name;
    if (!r.os.distroId.empty()) out << " (" << r.os.distroId;
    if (!r.os.version.empty()) out << " " << r.os.version;
    out << ")" << "\n";

    out << "Kernel: " << r.kernel.release << " [" << r.kernel.arch << "]";
    if (r.kernel.isRealtime) out << " REALTIME";
    out << "\n";

    out << "CPU: " << r.cpu.model << "\n";
    out << "  Cores: " << r.cpu.cores << " physical, " << r.cpu.threads << " logical\n";
    if (r.cpu.freqMHz > 0) out << "  Freq: " << r.cpu.freqMHz << " MHz\n";
    if (!r.cpu.governor.empty()) out << "  Governor: " << r.cpu.governor << "\n";
    out << "  Scheduler: " << r.kernel.scheduler << "\n";

    out << "Memory: " << (r.memory.totalKB / 1024) << " MB total, "
        << (r.memory.freeKB / 1024) << " MB free\n";
    out << "  Swap: " << (r.memory.swapTotalKB / 1024) << " MB ("
        << (r.memory.swapFreeKB / 1024) << " MB free)\n";
    out << "  HugePages: " << (r.memory.hugePagesEnabled ? "enabled" : "disabled") << "\n";

    out << "GPU: " << (r.gpu.renderer.empty() ? r.gpu.vendor : r.gpu.renderer) << "\n";
    if (!r.gpu.driverVersion.empty()) out << "  Driver: " << r.gpu.driverVersion << "\n";

    out << "Process: PID " << r.process.pid
        << ", nice " << r.process.nice
        << ", RSS " << (r.process.rssKB / 1024) << " MB"
        << ", VM " << (r.process.vmSizeKB / 1024) << " MB\n";
    out << "  FDs: " << r.process.fdCount << "\n";
    if (r.process.memlockLimitKB == (unsigned long)-1)
        out << "  Memlock: unlimited\n";
    else
        out << "  Memlock: " << (r.process.memlockLimitKB / 1024) << " MB\n";

    out << "Disk: " << r.disk.fsType << " on " << r.disk.mount
        << ", " << r.disk.totalGB << " GB total, " << r.disk.freeGB << " GB free\n";

    return out.str();
}

} // namespace hv
