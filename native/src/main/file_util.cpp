#include "file_util.hpp"
#include <fstream>
#include <ctime>
#include <cstring>

namespace hv {

#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0755)
#endif

bool createDirectories(const std::string& path) {
    if (path.empty() || path.find("..") != std::string::npos) return false;
    std::string current;
    for (size_t i = 0; i < path.size(); i++) {
        current += path[i];
        if ((path[i] == '/' || path[i] == '\\') && !current.empty()) {
            MKDIR(current.c_str());
        }
    }
    MKDIR(path.c_str());
    return true;
}

bool fileExists(const std::string& path) {
    std::ifstream f(path);
    return f.good();
}

bool appendToFile(const std::string& path, const std::string& text) {
    std::ofstream f(path, std::ios::app);
    if (!f) return false;
    f << text;
    return f.good();
}

bool writeFile(const std::string& path, const std::string& text) {
    std::ofstream f(path);
    if (!f) return false;
    f << text;
    return f.good();
}

bool createLoggerDir(const std::string& basePath, std::string& outLoggerPath) {
    outLoggerPath = basePath + "/logger";
    return createDirectories(outLoggerPath);
}

std::string timestamp() {
    char buf[32] = {};
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    if (t) strftime(buf, sizeof(buf), "[%H:%M:%S]", t);
    return buf;
}

std::string date() {
    char buf[16] = {};
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    if (t) strftime(buf, sizeof(buf), "%Y-%m-%d", t);
    return buf;
}

} // namespace hv
