#include "info.hpp"
#include <jni.h>
#include <cstring>

extern "C" {

JNIEXPORT jstring JNICALL Java_com_cppclient_CppNative_getSystemReport(JNIEnv* env, jclass cls) {
    auto report = hv::gatherAll();
    // Also gather Java info since we have JNI env
    report.java = hv::gatherJavaInfo(env);
    std::string formatted = hv::formatReport(report);
    return env->NewStringUTF(formatted.c_str());
}

JNIEXPORT jstring JNICALL Java_com_cppclient_CppNative_getOsName(JNIEnv* env, jclass cls) {
    auto os = hv::gatherOsInfo();
    std::string name;
    if (!os.name.empty()) {
        name = os.name;
        if (!os.distroId.empty()) {
            name += " [";
            if (os.isDebian) name += "Debian";
            else if (os.isArch) name += "Arch";
            else if (os.isRedHat) name += "RedHat";
            else name += os.distroId;
            name += "]";
        }
    } else {
        name = "Unknown";
    }
    return env->NewStringUTF(name.c_str());
}

} // extern "C"
