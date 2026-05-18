#include "safe.hpp"
#include <thread>
#include <chrono>
#include <sstream>
#include <cstring>

namespace hv {
namespace safe {

void sleepSafe(int ms) {
    if (ms <= 0 || ms > 60000) return;
    try { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
    catch (...) {}
}

std::string threadId() {
    std::ostringstream oss;
    oss << std::this_thread::get_id();
    return oss.str();
}

} // namespace safe
} // namespace hv
