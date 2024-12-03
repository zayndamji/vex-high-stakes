#include "barc/intake.hpp"

using namespace barc;

Intake::Intake(pros::MotorGroup &motors, pros::Optical &optical, pros::adi::Pneumatics &piston,
               AllianceColor color)
    : motors(motors), optical(optical), piston(piston), color(color) {}

void Intake::setTaskEnabled(bool taskEnabled) { this->taskEnabled = taskEnabled; }

void Intake::run() {
  if (intakeTask == nullptr) {
    intakeTask = new pros::Task{[&] {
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

void Intake::setDirection(IntakeDirection direction) { this->direction = direction; }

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

AllianceColor Intake::get_current_color() {
  double hue = optical.get_hue();
  double saturation = optical.get_saturation();

  AllianceColor current_color = NONE;
  if ((hue > 340 || hue < 10) && saturation > 0.35) {
    current_color = RED;
  } else if ((hue > 170 && hue < 220) && saturation > 0.35) {
    current_color = BLUE;
  }

  // if detected object is far, then it's not a ring
  if (optical.get_proximity() < 45) {
    current_color = NONE;
  }

  // printf("%lf, %lf, %d, %d\n", hue, saturation, current_color,
  // optical.get_proximity());

  return current_color;
}

void Intake::colorSort() {
  switch (direction) {
  case FORWARDS: {
    AllianceColor current_color = get_current_color();

    if (current_color == color || current_color == NONE) {
      motors.move(127);
      // piston.set_value(false);
    } else {
      motors.move(127);
      // piston.set_value(true);
    }

    break;
  }

  case REVERSE:
    motors.move(-127);
    break;
  case STOPPED:
    motors.move(0);
    break;
  }
}