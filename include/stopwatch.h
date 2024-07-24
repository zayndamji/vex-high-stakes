#pragma once

#include "pros/rtos.hpp"
#include <string>

class Stopwatch {
  public:
    Stopwatch();
    Stopwatch(std::string name);
    void setName(std::string name);
    uint32_t get();
    void reset();
    std::ostream& operator<<(std::ostream& out);
  private:
    uint32_t startTime;
    std::string name;
};

extern Stopwatch stopwatch;