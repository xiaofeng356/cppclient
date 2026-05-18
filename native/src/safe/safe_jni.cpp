#include "safe.hpp"
#include <cstring>
#include <cmath>

namespace hv {
namespace safe {

std::string getJString(JNIEnv* env, jstring str) {
    if (!env || !str) return {};
    const char* chars = env->GetStringUTFChars(str, nullptr);
    if (!chars) return {};
    std::string result(chars);
    env->ReleaseStringUTFChars(str, chars);
    return result;
}

bool getFloatArray(JNIEnv* env, jfloatArray arr, float* out, int len) {
    if (!env || !arr || !out || len <= 0) return false;
    jsize actual = env->GetArrayLength(arr);
    if (actual < len) return false;
    env->GetFloatArrayRegion(arr, 0, len, out);
    return !checkJniException(env);
}

bool getDoubleArray(JNIEnv* env, jdoubleArray arr, double* out, int len) {
    if (!env || !arr || !out || len <= 0) return false;
    jsize actual = env->GetArrayLength(arr);
    if (actual < len) return false;
    env->GetDoubleArrayRegion(arr, 0, len, out);
    return !checkJniException(env);
}

jfloatArray newFloatArray(JNIEnv* env, int len, const float* data) {
    if (!env || len <= 0 || !data) return nullptr;
    jfloatArray arr = env->NewFloatArray(len);
    if (!arr) return nullptr;
    env->SetFloatArrayRegion(arr, 0, len, data);
    if (checkJniException(env)) return nullptr;
    return arr;
}

jdoubleArray newDoubleArray(JNIEnv* env, int len, const double* data) {
    if (!env || len <= 0 || !data) return nullptr;
    jdoubleArray arr = env->NewDoubleArray(len);
    if (!arr) return nullptr;
    env->SetDoubleArrayRegion(arr, 0, len, data);
    if (checkJniException(env)) return nullptr;
    return arr;
}

jstring newString(JNIEnv* env, const std::string& str) {
    if (!env) return nullptr;
    return env->NewStringUTF(str.c_str());
}

bool checkJniException(JNIEnv* env) {
    if (!env) return false;
    if (env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
        return true;
    }
    return false;
}

bool runCatching(std::function<void()> fn) {
    if (!fn) return false;
    try {
        fn();
        return true;
    } catch (const std::exception&) {
        return false;
    } catch (...) {
        return false;
    }
}

} // namespace safe
} // namespace hv
