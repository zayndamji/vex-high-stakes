#include "barc/chassis.hpp"
#include "barc/odom.hpp"

using namespace barc;

Chassis::Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
                 float trackWidth, float wheelDiameter, float rpm,
                 Odometry odometry)
  : leftMotors(leftMotors), rightMotors(rightMotors),
    trackWidth(trackWidth), wheelDiameter(wheelDiameter), rpm(rpm),
    odometry{odometry} {};