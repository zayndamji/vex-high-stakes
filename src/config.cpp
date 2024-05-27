#include "config.h"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::Motor leftMotorF(-1, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorM(-2, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorB(-3, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::Motor rightMotorF(4, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorM(5, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorB(6, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::IMU inertial(7);

Chassis chassis(
  NO_TRACKER_YES_ODOM,
  {leftMotorF, leftMotorM, leftMotorB},
  {rightMotorF, rightMotorM, rightMotorB},
  3.2,
  0.6,
  360,
  6,
  0,
  0,
  0
);

void setDefaultConstants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.setDriveConstants(11, 1.4, 0, 10, 0);
  chassis.setHeadingConstants(6, .4, 0, 1, 0);
  chassis.setTurnConstants(12, .33, .025, 2.96, 10);
  chassis.setPivotConstants(12, .3, .01, 2, 15);

  // Each exit condition set is in the form (settle_error, settle_time, timeout).
  chassis.setDriveExitConditions(1.5, 25, 2000);
  chassis.setTurnExitConditions(4, 30, 1000);
  chassis.setPivotExitConditions(1.5, 50, 1500);
}

void setDefaultOdomConstants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.setDriveConstants(8, 1.5, 0, 10, 0);
  chassis.setHeadingConstants(6, .4, 0, 1, 0);
  chassis.setTurnConstants(8, .2, .03, .5, 15);
  chassis.setPivotConstants(12, .2, .001, 0.2, 5);

  // Each exit condition set is in the form (settle_error, settle_time, timeout).
  chassis.setDriveExitConditions(3, 300, 5000);
  chassis.setTurnExitConditions(3, 300, 3000);
  chassis.setPivotExitConditions(1, 300, 3000);
}