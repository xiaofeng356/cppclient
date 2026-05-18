#include "info.hpp"
#include <fstream>
#include <string>
#include <cstring>
#ifdef __linux__
#include <sys/statvfs.h>
#endif
#ifdef _WIN32
#include <windows.h>
#endif

namespace hv {

DiskInfo gatherDiskInfo() {
    DiskInfo info{};
    info.mount = ".";

#ifdef __linux__
    struct statvfs vfs;
    if (statvfs(".", &vfs) == 0) {
        info.totalGB = (uint64_t)((double)vfs.f_blocks * vfs.f_frsize / (1024.0 * 1024.0 * 1024.0));
        info.freeGB = (uint64_t)((double)vfs.f_bfree * vfs.f_frsize / (1024.0 * 1024.0 * 1024.0));
    }
    std::ifstream f("/proc/self/mountinfo");
    std::string line;
    while (std::getline(f, line)) {
        if (line.find(" / ") != std::string::npos) {
            auto dash = line.rfind(" - ");
            if (dash != std::string::npos) {
                std::string after = line.substr(dash + 3);
                auto sp = after.find(' ');
                if (sp != std::string::npos) info.fsType = after.substr(0, sp);
            }
            break;
        }
    }
#endif

#ifdef _WIN32
    ULARGE_INTEGER freeBytes, totalBytes;
    if (GetDiskFreeSpaceExA(".", &freeBytes, &totalBytes, nullptr)) {
        info.totalGB = totalBytes.QuadPart / (1024ULL * 1024 * 1024);
        info.freeGB = freeBytes.QuadPart / (1024ULL * 1024 * 1024);
    }
    info.fsType = "NTFS";
#endif

    return info;
}

} // namespace hv
