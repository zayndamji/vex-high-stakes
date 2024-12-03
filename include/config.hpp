#pragma once

#include "barc/arm.hpp"
#include "barc/chassis.hpp"
#include "barc/intake.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"

extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;
extern pros::IMU imu;

extern barc::Chassis chassis;

extern barc::Odometry twoWheelOdometry;

extern barc::Intake intake;

extern barc::Arm arm;