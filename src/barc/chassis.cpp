#include "barc/chassis.hpp"
#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "barc/exitCondition.hpp"

using namespace barc;

Chassis::Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
                 float trackWidth, float wheelDiameter, float rpm,
                 Odometry* odometry, PID lateralPID, PID angularPID,
                 ExitCondition lateralExit, ExitCondition angularExit, float slew)
  : leftMotors(leftMotors), rightMotors(rightMotors),
    trackWidth(trackWidth), wheelDiameter(wheelDiameter), rpm(rpm),
    odometry{odometry}, lateralPID(lateralPID), angularPID(angularPID),
    lateralExit(lateralExit), angularExit(angularExit), slew(slew) {};