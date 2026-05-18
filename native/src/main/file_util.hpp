#pragma once
#include <string>
#include <vector>

namespace hv {

// File/directory operations (safe, no crash)
bool createDirectories(const std::string& path);
bool fileExists(const std::string& path);
bool appendToFile(const std::string& path, const std::string& text);
bool writeFile(const std::string& path, const std::string& text);
bool createLoggerDir(const std::string& basePath, std::string& outLoggerPath);

// Returns formatted timestamp [HH:MM:SS]
std::string timestamp();

// Returns formatted date YYYY-MM-DD
std::string date();

} // namespace hv
