#pragma once
#include <jni.h>
#include <string>
#include <functional>

namespace hv {
namespace safe {

// Safe JNI string extraction (never crashes, returns empty on error)
std::string getJString(JNIEnv* env, jstring str);

// Safe float array extraction
bool getFloatArray(JNIEnv* env, jfloatArray arr, float* out, int len);

// Safe double array extraction
bool getDoubleArray(JNIEnv* env, jdoubleArray arr, double* out, int len);

// Safe float array creation
jfloatArray newFloatArray(JNIEnv* env, int len, const float* data);

// Safe double array creation
jdoubleArray newDoubleArray(JNIEnv* env, int len, const double* data);

// Safe string creation
jstring newString(JNIEnv* env, const std::string& str);

// Safe env var get (never crashes)
std::string getEnv(const std::string& name);

// Safe env var set (never crashes)
bool setEnv(const std::string& name, const std::string& value);

// Safe file read (returns empty on failure)
std::string readFile(const std::string& path);

// Safe file write (returns false on failure)
bool writeFile(const std::string& path, const std::string& content);

// Clamp floating point to safe range
float clamp(float v, float min, float max);
double clamp(double v, double min, double max);

// Check if float/double is finite (not NaN, not Inf)
bool isFinite(float v);
bool isFinite(double v);

// Safe angle normalization (keeps yaw in [-180,180], pitch in [-90,90])
void normalizeAngles(float& yaw, float& pitch);

// Safe memory copy with bounds check
bool memcpySafe(void* dst, size_t dstSize, const void* src, size_t srcSize);

// Sanitize string (remove non-printable, truncate)
std::string sanitize(const std::string& input, size_t maxLen = 1024);

// Execute with exception catch (returns true if no exception)
bool runCatching(std::function<void()> fn);

// JNI exception check and clear
bool checkJniException(JNIEnv* env);

// Safe sleep (never throws)
void sleepSafe(int milliseconds);

// Validate pointer
bool isValidPtr(const void* ptr);

// Validate integer range
bool inRange(int val, int min, int max);

// Validate double range (also checks finite)
bool inRange(double val, double min, double max);

// Validate safe file path (no traversal)
bool isSafePath(const std::string& path);

// Setup crash signal handlers (SIGSEGV, SIGFPE, SIGABRT, SIGILL)
bool setupCrashHandler();
void restoreCrashHandler();

// Get current thread ID
std::string threadId();

} // namespace safe
} // namespace hv
