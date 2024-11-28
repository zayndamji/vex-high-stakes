#include "main.h"

using namespace barc;

Chassis::Chassis(const std::initializer_list<std::int8_t> leftPorts,
                 const std::initializer_list<std::int8_t> rightPorts,
                 const pros::v5::MotorGears gearset,
                 float trackWidth, float wheelDiameter, float rpm)
  : leftMotors(leftPorts, gearset, pros::MotorUnits::degrees),
    rightMotors(rightPorts, gearset, pros::MotorUnits::degrees),
    trackWidth(trackWidth), wheelDiameter(wheelDiameter), rpm(rpm) { }

pros::MotorGroup* Chassis::getLeftMotors() {
  return &leftMotors;
};

pros::MotorGroup* Chassis::getRightMotors() {
  return &rightMotors;
};