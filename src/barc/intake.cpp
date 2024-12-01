#include "barc/intake.hpp"

using namespace barc;

Intake::Intake(pros::MotorGroup& motors, pros::Optical& optical, pros::adi::Pneumatics& piston)
  : motors(motors), optical(optical), piston(piston) {}

void Intake::setTaskEnabled(bool taskEnabled) {
  this->taskEnabled = taskEnabled;
}

void Intake::run() {
  if (intakeTask == nullptr) {
    intakeTask = new pros::Task {[&] {
      uint32_t last = pros::c::millis();
      while (true) {
        if (taskEnabled) {
          if (colorSortEnabled) {
            colorSort();
          } else {
            move();
          }
        }

        pros::c::task_delay_until(&last, 10);
      }
    }};
  }
}

void Intake::setDirection(IntakeDirection direction) {
  this->direction = direction;
}

void Intake::move() {
  switch (direction) {
    case FORWARDS:
      motors.move(127);
      break;
    case REVERSE:
      motors.move(-127);
      break;
    case STOPPED:
      motors.move(0);
      break;
  }
}

void Intake::setColorSortEnabled(bool colorSortEnabled) {
  this->colorSortEnabled = colorSortEnabled;
}

void Intake::colorSort() {
  switch (direction) {
    case FORWARDS:
      motors.move(127);
      break;
    case REVERSE:
      motors.move(-127);
      break;
    case STOPPED:
      motors.move(0);
      break;
  }
}