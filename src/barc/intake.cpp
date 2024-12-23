#include "barc/intake.hpp"

using namespace barc;

Intake::Intake(pros::MotorGroup &motors, pros::Optical &optical, pros::adi::Pneumatics &piston,
               AllianceColor color)
    : motors(motors), optical(optical), piston(piston), color(color) {
  optical.set_led_pwm(100);
  optical.set_integration_time(10);
}

void Intake::setTaskEnabled(bool taskEnabled) { this->taskEnabled = taskEnabled; }

bool Intake::getTaskEnabled() { return taskEnabled; }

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
  } else if ((hue > 170 && hue < 225) && saturation > 0.40) {
    current_color = BLUE;
  }

  // if detected object is far, then it's not a ring
  if (optical.get_proximity() < 45) {
    current_color = NONE;
  }

  // printf("%lf, %lf, %d, %d\n", hue, saturation, current_color, optical.get_proximity());

  return current_color;
}

AllianceColor last_color = NONE;
void Intake::colorSort() {
  switch (direction) {
  case FORWARDS: {
    AllianceColor current_color = get_current_color();

    if (current_color == color || current_color == NONE) {
      if (last_color != color && last_color != NONE) {
        motors.move(127);
        piston.set_value(true);
        pros::delay(400);
      } else {
        motors.move(127);
        piston.set_value(false);
      }
    } else {
      // printf("Blue\n");
      motors.move(127);
      piston.set_value(true);
    }

    last_color = current_color;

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