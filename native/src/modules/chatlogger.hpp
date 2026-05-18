#pragma once
#include <string>

namespace hv {

class ChatLogger {
public:
    void setLoggerPath(const std::string& path);

    // Log a chat message
    bool logMessage(const std::string& message, const std::string& sender,
                    bool isIncoming);

    // Log commands sent
    bool logCommand(const std::string& command);

private:
    std::string m_loggerPath;
    std::string datePrefix();
};

} // namespace hv
