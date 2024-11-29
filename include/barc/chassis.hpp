#pragma once

#include "barc/exitCondition.hpp"
#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "pros/motor_group.hpp"

namespace barc {

class Chassis {
  public:
    Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
            float trackWidth, float wheelDiameter, float rpm,
            Odometry* odometry, PID lateralPID, PID angularPID,
            ExitCondition lateralExit, ExitCondition angularExit,
            float slew);

  private:
    pros::MotorGroup* leftMotors;
    pros::MotorGroup* rightMotors;

    float trackWidth;
    float wheelDiameter;
    float rpm;

    Odometry* odometry;
    PID lateralPID;
    PID angularPID;
    ExitCondition lateralExit;
    ExitCondition angularExit;

    float slew;
};

}