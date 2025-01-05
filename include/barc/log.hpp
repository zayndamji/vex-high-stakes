#pragma once

namespace barc {

enum LogLevel { NOTHING = 0, INFO, DEBUG, TRACE };

template <typename... Args> void logMessage(LogLevel level, const char *format, Args...);

extern LogLevel currentLevel;

} // namespace barc