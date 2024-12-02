#pragma once

#include "pros/motor_group.hpp"
#include "pros/rotation.hpp"

namespace barc {

class Arm {
public:
  Arm(pros::MotorGroup &motors, pros::Rotation &rotation);

private:
  pros::MotorGroup &motors;
  pros::Rotation &rotation;
};

} // namespace barc