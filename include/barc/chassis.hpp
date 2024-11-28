#pragma once

#include "pros/motor_group.hpp"

namespace barc {

class Chassis {
  public:
    Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
               float trackWidth, float wheelDiameter, float rpm);

  private:
    pros::MotorGroup* leftMotors;
    pros::MotorGroup* rightMotors;
    float trackWidth;
    float wheelDiameter;
    float rpm;
};

}