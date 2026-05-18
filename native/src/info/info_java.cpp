#include "info.hpp"
#include <jni.h>
#include <cstring>

namespace hv {

JavaInfo gatherJavaInfo(JNIEnv* env) {
    JavaInfo info{};

    if (!env) return info;

    // Get system properties via JNI
    jclass sys = env->FindClass("java/lang/System");
    if (!sys) return info;

    jmethodID getProp = env->GetStaticMethodID(sys, "getProperty", "(Ljava/lang/String;)Ljava/lang/String;");
    if (!getProp) return info;

    auto getStr = [&](const char* key) -> std::string {
        jstring val = (jstring)env->CallStaticObjectMethod(sys, getProp, env->NewStringUTF(key));
        if (!val) return "";
        const char* c = env->GetStringUTFChars(val, nullptr);
        std::string s(c);
        env->ReleaseStringUTFChars(val, c);
        return s;
    };

    info.version = getStr("java.version");
    info.home = getStr("java.home");

    // Runtime info
    jclass rt = env->FindClass("java/lang/Runtime");
    if (rt) {
        jmethodID getRt = env->GetStaticMethodID(rt, "getRuntime", "()Ljava/lang/Runtime;");
        jmethodID maxMem = env->GetMethodID(rt, "maxMemory", "()J");
        jmethodID totalMem = env->GetMethodID(rt, "totalMemory", "()J");
        jmethodID freeMem = env->GetMethodID(rt, "freeMemory", "()J");
        jmethodID availProc = env->GetMethodID(rt, "availableProcessors", "()I");

        if (getRt && maxMem && availProc) {
            jobject runtime = env->CallStaticObjectMethod(rt, getRt);
            if (runtime) {
                info.maxMemoryMB = env->CallLongMethod(runtime, maxMem) / (1024 * 1024);
                jlong total = env->CallLongMethod(runtime, totalMem);
                jlong free = env->CallLongMethod(runtime, freeMem);
                info.heapUsedMB = (total - free) / (1024 * 1024);
                info.availableProcessors = env->CallIntMethod(runtime, availProc);
            }
        }
    }

    return info;
}

} // namespace hv
