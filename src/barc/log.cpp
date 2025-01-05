#include "barc/log.hpp"
#include <cstdio>

using namespace barc;

LogLevel currentLevel = NOTHING;

template <typename... Args>
void barc::logMessage(LogLevel level, const char *format, Args... args) {
  if (currentLevel < level)
    return;

  printf(format, args...);
}