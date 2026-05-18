#include "safe.hpp"
#include <cstring>
#include <csignal>

namespace hv {
namespace safe {

// Platform-specific signal handlers
#ifdef __linux__
#include <sys/prctl.h>
static bool signalsSetup = false;

static void handleCrash(int sig) {
    // Prevent recursive crashes
    signal(sig, SIG_DFL);
    // Minimal safe write — can't use stdio in signal handler
    const char* msg = "[CppClient] Native crash detected, restart recommended\n";
    write(STDERR_FILENO, msg, strlen(msg));
    // Re-raise with default handler
    raise(sig);
}

bool setupCrashHandler() {
    if (signalsSetup) return true;
    signal(SIGSEGV, handleCrash);
    signal(SIGFPE, handleCrash);
    signal(SIGABRT, handleCrash);
    signal(SIGILL, handleCrash);
    signalsSetup = true;
    return true;
}

void restoreCrashHandler() {
    signal(SIGSEGV, SIG_DFL);
    signal(SIGFPE, SIG_DFL);
    signal(SIGABRT, SIG_DFL);
    signal(SIGILL, SIG_DFL);
    signalsSetup = false;
}

#else
bool setupCrashHandler() { return false; }
void restoreCrashHandler() {}
#endif

} // namespace safe
} // namespace hv
