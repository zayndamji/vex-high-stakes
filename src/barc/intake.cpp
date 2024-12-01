#include "barc/intake.hpp"

using namespace barc;

Intake::Intake(pros::MotorGroup& motors, pros::Optical& optical)
  : motors(motors), optical(optical) {}