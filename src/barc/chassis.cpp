#include "barc/chassis.hpp"

using namespace barc;

Chassis::Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
                 float trackWidth, float wheelDiameter, float rpm)
  : leftMotors(leftMotors), rightMotors(rightMotors),
    trackWidth(trackWidth), wheelDiameter(wheelDiameter), rpm(rpm) {};