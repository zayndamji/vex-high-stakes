#include "stopwatch.h"

Stopwatch::Stopwatch() {
  Stopwatch("NoName");
}

Stopwatch::Stopwatch(std::string name) {
  this->name = name;
  reset();
}

uint32_t Stopwatch::get() {
  return pros::millis() - startTime;
}

void Stopwatch::reset() {
  startTime = pros::millis();
}