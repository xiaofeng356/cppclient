#include "chatlogger.hpp"
#include "../main/file_util.hpp"
#include <sstream>

namespace hv {

void ChatLogger::setLoggerPath(const std::string& path) {
    m_loggerPath = path;
}

std::string ChatLogger::datePrefix() {
    return "chat_" + date();
}

bool ChatLogger::logMessage(const std::string& message, const std::string& sender,
                             bool isIncoming) {
    if (m_loggerPath.empty() || message.empty()) return false;

    std::string logFile = m_loggerPath + "/" + datePrefix() + ".log";
    std::ostringstream entry;
    entry << timestamp() << " "
          << (isIncoming ? "<-- " : "--> ")
          << (sender.empty() ? "" : sender + ": ")
          << message << "\n";

    return appendToFile(logFile, entry.str());
}

bool ChatLogger::logCommand(const std::string& command) {
    if (m_loggerPath.empty() || command.empty()) return false;

    std::string logFile = m_loggerPath + "/commands.log";
    std::ostringstream entry;
    entry << timestamp() << " " << command << "\n";

    return appendToFile(logFile, entry.str());
}

} // namespace hv
