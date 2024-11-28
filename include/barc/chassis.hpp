#pragma once

#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "pros/motor_group.hpp"

namespace barc {

class Chassis {
  public:
    Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
            float trackWidth, float wheelDiameter, float rpm,
            Odometry* odometry, PID lateralPID, PID angularPID);

  private:
    pros::MotorGroup* leftMotors;
    pros::MotorGroup* rightMotors;

    float trackWidth;
    float wheelDiameter;
    float rpm;

    Odometry* odometry;
    PID lateralPID;
    PID angularPID;
};

}