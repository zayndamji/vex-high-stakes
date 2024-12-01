#include "barc/intake.hpp"

using namespace barc;

Intake::Intake(pros::MotorGroup& motors, pros::Optical& optical)
  : motors(motors), optical(optical) {}

void Intake::setTaskEnabled(bool taskEnabled) {
  this->taskEnabled = taskEnabled;
}

void Intake::run() {
  if (intakeTask == nullptr) {
    intakeTask = new pros::Task {[&] {
      uint32_t last = pros::c::millis();
      while (true) {
        if (taskEnabled) {
          // TODO: move intake
        }

        pros::c::task_delay_until(&last, 10);
      }
    }};
  }
}