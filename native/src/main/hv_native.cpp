#include <jni.h>
#include <cstring>
#include <vector>
#include "../modules/aimbot.hpp"
#include "../modules/esp.hpp"
#include "../modules/killaura.hpp"
#include "../modules/autototem.hpp"
#include "../modules/velocity.hpp"
#include "../modules/flight.hpp"
#include "../modules/coordlogger.hpp"
#include "../modules/chatlogger.hpp"
#include "../utils/math_utils.hpp"
#include "../utils/game_utils.hpp"
#include "../optimizations/optimizer.hpp"
#include "file_util.hpp"

static hv::AimbotSolver g_aimbot;
static hv::ESPRenderer g_esp;
static hv::KillauraSolver g_killaura;
static hv::AutoTotemSolver g_autototem;
static hv::VelocitySolver g_velocity;
static hv::FlightSolver g_flight;
static hv::CoordLogger g_coordLogger;
static hv::ChatLogger g_chatLogger;
static hv::GameOptimizer g_optimizer;

extern "C" {

JNIEXPORT void JNICALL Java_com_cppclient_CppNative_init(JNIEnv* env, jclass cls) {}
JNIEXPORT void JNICALL Java_com_cppclient_CppNative_shutdown(JNIEnv* env, jclass cls) {}

JNIEXPORT void JNICALL Java_com_cppclient_CppNative_onClientTick(JNIEnv* env, jclass cls, jfloat partialTicks) {}

JNIEXPORT void JNICALL Java_com_cppclient_CppNative_onWorldRender(
    JNIEnv* env, jclass cls,
    jfloatArray projMatrix, jfloatArray modelMatrix,
    jint w, jint h
) {}

// ====== Aimbot ======
JNIEXPORT jfloatArray JNICALL Java_com_cppclient_CppNative_calculateAimAngles(
    JNIEnv* env, jclass cls,
    jdouble localX, jdouble localY, jdouble localZ,
    jdouble targetX, jdouble targetY, jdouble targetZ,
    jfloat currentYaw, jfloat currentPitch,
    jfloat aimSpeed, jfloat aimFov
) {
    math::Vec3 localPos(localX, localY, localZ);
    math::Vec3 targetPos(targetX, targetY, targetZ);
    math::Angles result = g_aimbot.calculateAimAngles(
        localPos, targetPos, currentYaw, currentPitch, aimSpeed, aimFov);

    jfloatArray arr = env->NewFloatArray(2);
    if (arr) {
        jfloat vals[2] = {result.yaw, result.pitch};
        env->SetFloatArrayRegion(arr, 0, 2, vals);
    }
    return arr;
}

// ====== Killaura ======
JNIEXPORT jboolean JNICALL Java_com_cppclient_CppNative_shouldAttack(
    JNIEnv* env, jclass cls,
    jdouble localX, jdouble localY, jdouble localZ,
    jdouble targetX, jdouble targetY, jdouble targetZ,
    jfloat targetYaw, jfloat targetPitch,
    jdouble range, jfloat fov
) {
    math::Vec3 localPos(localX, localY, localZ);
    math::Vec3 targetPos(targetX, targetY, targetZ);
    bool attack = g_killaura.shouldAttack(localPos, targetPos, range, fov);
    return attack ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jint JNICALL Java_com_cppclient_CppNative_selectTarget(
    JNIEnv* env, jclass cls,
    jdoubleArray positions, jobjectArray targetData,
    jint mode, jint sort
) {
    return -1; // Simplified for now
}

JNIEXPORT jfloatArray JNICALL Java_com_cppclient_CppNative_calculateKillauraAngles(
    JNIEnv* env, jclass cls,
    jdouble localX, jdouble localY, jdouble localZ,
    jdouble targetX, jdouble targetY, jdouble targetZ,
    jfloat currentYaw, jfloat currentPitch, jfloat speed
) {
    math::Vec3 localPos(localX, localY, localZ);
    math::Vec3 targetPos(targetX, targetY, targetZ);
    math::Angles result = g_killaura.calculateAngles(localPos, targetPos, currentYaw, currentPitch, speed);

    jfloatArray arr = env->NewFloatArray(2);
    if (arr) {
        jfloat vals[2] = {result.yaw, result.pitch};
        env->SetFloatArrayRegion(arr, 0, 2, vals);
    }
    return arr;
}

// ====== ESP ======
JNIEXPORT jfloatArray JNICALL Java_com_cppclient_CppNative_worldToScreen(
    JNIEnv* env, jclass cls,
    jdouble x, jdouble y, jdouble z,
    jfloatArray projMatrix, jfloatArray modelMatrix,
    jint w, jint h
) {
    float proj[16], model[16];
    env->GetFloatArrayRegion(projMatrix, 0, 16, proj);
    env->GetFloatArrayRegion(modelMatrix, 0, 16, model);

    auto screen = g_esp.worldToScreen(x, y, z, proj, model, w, h);
    if (!screen.visible) return nullptr;

    jfloatArray arr = env->NewFloatArray(2);
    if (arr) {
        jfloat vals[2] = {screen.x, screen.y};
        env->SetFloatArrayRegion(arr, 0, 2, vals);
    }
    return arr;
}

JNIEXPORT jfloatArray JNICALL Java_com_cppclient_CppNative_getESPBox(
    JNIEnv* env, jclass cls,
    jdouble x, jdouble y, jdouble z, jdouble height,
    jfloatArray projMatrix, jfloatArray modelMatrix,
    jint w, jint h, jfloat health, jfloat maxHealth
) {
    float proj[16], model[16];
    env->GetFloatArrayRegion(projMatrix, 0, 16, proj);
    env->GetFloatArrayRegion(modelMatrix, 0, 16, model);

    auto box = g_esp.getBoxData(x, y, z, height, proj, model, w, h, health, maxHealth);
    if (!box.visible) return nullptr;

    jfloatArray arr = env->NewFloatArray(5);
    if (arr) {
        jfloat vals[5] = {box.centerX, box.topY, box.bottomY, box.health, box.maxHealth};
        env->SetFloatArrayRegion(arr, 0, 5, vals);
    }
    return arr;
}

// ====== Velocity ======
JNIEXPORT jfloatArray JNICALL Java_com_cppclient_CppNative_modifyVelocity(
    JNIEnv* env, jclass cls,
    jfloat velX, jfloat velY, jfloat velZ,
    jfloat horizontal, jfloat vertical
) {
    jfloatArray arr = env->NewFloatArray(3);
    if (arr) {
        jfloat vals[3] = {velX * horizontal, velY * vertical, velZ * horizontal};
        env->SetFloatArrayRegion(arr, 0, 3, vals);
    }
    return arr;
}

// ====== AutoTotem ======
JNIEXPORT jintArray JNICALL Java_com_cppclient_CppNative_solveAutoTotem(
    JNIEnv* env, jclass cls,
    jboolean hasTotemOffhand, jintArray inventoryItems,
    jint currentSlot, jboolean preferSlot, jboolean autoSwitch
) {
    jint* items = env->GetIntArrayElements(inventoryItems, nullptr);
    jsize invSize = env->GetArrayLength(inventoryItems);

    auto result = g_autototem.solve(hasTotemOffhand, items, invSize,
                                     currentSlot, preferSlot, autoSwitch);

    env->ReleaseIntArrayElements(inventoryItems, items, JNI_ABORT);

    jintArray arr = env->NewIntArray(3);
    if (arr) {
        jint vals[3] = {result.action, result.totemSlot, result.targetSlot};
        env->SetIntArrayRegion(arr, 0, 3, vals);
    }
    return arr;
}

// ====== Velocity ======
JNIEXPORT jfloatArray JNICALL Java_com_cppclient_CppNative_solveVelocity(
    JNIEnv* env, jclass cls,
    jfloat velX, jfloat velY, jfloat velZ,
    jfloat horizontal, jfloat vertical,
    jstring mode, jboolean onlyHurt, jint hurtTime
) {
    const char* modeStr = env ? env->GetStringUTFChars(mode, nullptr) : "Cancel";
    auto result = g_velocity.solve(velX, velY, velZ, horizontal, vertical,
                                    modeStr ? modeStr : "Cancel", onlyHurt, hurtTime);
    if (modeStr) env->ReleaseStringUTFChars(mode, modeStr);

    jfloatArray arr = env->NewFloatArray(4);
    if (arr) {
        jfloat vals[4] = {result.x, result.y, result.z, result.modified ? 1.0f : 0.0f};
        env->SetFloatArrayRegion(arr, 0, 4, vals);
    }
    return arr;
}

// ====== Flight ======
JNIEXPORT jdoubleArray JNICALL Java_com_cppclient_CppNative_solveFlight(
    JNIEnv* env, jclass cls,
    jstring mode, jfloat speed,
    jdouble posX, jdouble posY, jdouble posZ,
    jboolean jumping, jboolean sneaking,
    jboolean glide, jboolean antiKick, jint packetCounter
) {
    const char* modeStr = env ? env->GetStringUTFChars(mode, nullptr) : "Vanilla";
    auto result = g_flight.solve(modeStr ? modeStr : "Vanilla", speed,
                                  posX, posY, posZ, jumping, sneaking,
                                  glide, antiKick, packetCounter);
    if (modeStr) env->ReleaseStringUTFChars(mode, modeStr);

    jdoubleArray arr = env->NewDoubleArray(6);
    if (arr) {
        jdouble vals[6] = {
            result.velX, result.velY, result.velZ,
            result.setVelocity ? 1.0 : 0.0,
            result.creativeFlying ? 1.0 : 0.0,
            result.flySpeed
        };
        env->SetDoubleArrayRegion(arr, 0, 6, vals);
    }
    return arr;
}

// ====== Optimizer ======
JNIEXPORT jfloat JNICALL Java_com_cppclient_CppNative_getOptimizedEntityDist(JNIEnv* env, jclass cls, jfloat base, jint quality) {
    return g_optimizer.getEntityRenderDist(base, quality);
}

JNIEXPORT jfloat JNICALL Java_com_cppclient_CppNative_getParticleMult(JNIEnv* env, jclass cls, jint quality) {
    return g_optimizer.getParticleMult(quality);
}

// ====== Logger Init ======
JNIEXPORT jstring JNICALL Java_com_cppclient_CppNative_initLogger(JNIEnv* env, jclass cls, jstring basePath) {
    const char* path = env->GetStringUTFChars(basePath, nullptr);
    if (!path) return env->NewStringUTF("");

    std::string dir = std::string(path) + "/cppclient";
    std::string loggerDir;
    hv::createDirectories(dir);
    hv::createLoggerDir(dir, loggerDir);

    g_coordLogger.setLoggerPath(loggerDir);
    g_chatLogger.setLoggerPath(loggerDir);

    env->ReleaseStringUTFChars(basePath, path);
    return env->NewStringUTF(loggerDir.c_str());
}

// ====== CoordLogger ======
JNIEXPORT jboolean JNICALL Java_com_cppclient_CppNative_logCoordDeath(
    JNIEnv* env, jclass cls,
    jdouble x, jdouble y, jdouble z,
    jfloat yaw, jfloat pitch, jstring dimension
) {
    const char* dim = env->GetStringUTFChars(dimension, nullptr);
    bool ok = g_coordLogger.onDeath(x, y, z, yaw, pitch, dim ? dim : "unknown");
    if (dim) env->ReleaseStringUTFChars(dimension, dim);
    return ok ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_cppclient_CppNative_logCoordLogin(
    JNIEnv* env, jclass cls,
    jdouble x, jdouble y, jdouble z,
    jfloat yaw, jfloat pitch, jstring dimension
) {
    const char* dim = env->GetStringUTFChars(dimension, nullptr);
    bool ok = g_coordLogger.onLogin(x, y, z, yaw, pitch, dim ? dim : "unknown");
    if (dim) env->ReleaseStringUTFChars(dimension, dim);
    return ok ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_cppclient_CppNative_logCoordTeleport(
    JNIEnv* env, jclass cls,
    jdouble x, jdouble y, jdouble z,
    jfloat yaw, jfloat pitch, jstring dimension
) {
    const char* dim = env->GetStringUTFChars(dimension, nullptr);
    bool ok = g_coordLogger.onTeleport(x, y, z, yaw, pitch, dim ? dim : "unknown");
    if (dim) env->ReleaseStringUTFChars(dimension, dim);
    return ok ? JNI_TRUE : JNI_FALSE;
}

// ====== ChatLogger ======
JNIEXPORT jboolean JNICALL Java_com_cppclient_CppNative_logChatMessage(
    JNIEnv* env, jclass cls,
    jstring message, jstring sender, jboolean isIncoming
) {
    const char* msg = env->GetStringUTFChars(message, nullptr);
    const char* snd = env->GetStringUTFChars(sender, nullptr);
    bool ok = g_chatLogger.logMessage(msg ? msg : "", snd ? snd : "", isIncoming);
    if (msg) env->ReleaseStringUTFChars(message, msg);
    if (snd) env->ReleaseStringUTFChars(sender, snd);
    return ok ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_cppclient_CppNative_logChatCommand(
    JNIEnv* env, jclass cls, jstring command
) {
    const char* cmd = env->GetStringUTFChars(command, nullptr);
    bool ok = g_chatLogger.logCommand(cmd ? cmd : "");
    if (cmd) env->ReleaseStringUTFChars(command, cmd);
    return ok ? JNI_TRUE : JNI_FALSE;
}

// ====== System Optimizer ======
JNIEXPORT jstring JNICALL Java_com_cppclient_CppNative_runOptimizations(JNIEnv* env, jclass cls, jint flags) {
    auto result = hv::runAllOptimizations();
    return env->NewStringUTF(result.message.c_str());
}

} // extern "C"
