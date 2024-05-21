#include "pros/rtos.hpp"
#include <string>

class Stopwatch {
  public:
    Stopwatch();
    Stopwatch(std::string name);
    uint32_t get();
    void reset();
  private:
    uint32_t startTime;
    std::string name;
};