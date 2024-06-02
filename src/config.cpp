#include "config.h"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::Motor leftMotorF(-17, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorM(-20, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorB(-10, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::Motor rightMotorF(12, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorM(11, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorB(1, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::IMU inertial(3);

/*
  width of drivetrain: 10.75 in 
  drivetrain wheel to vertical odom (center to center): 2.28125 in (2 and 9/32 in)
  length of drivetrain: 14 in
  end of drivetrain to horizontal: 1.5 in 
*/
Drive chassis(
  drive_types::TANK_TWO_ROTATION,
  {leftMotorF, leftMotorM, leftMotorB},
  {rightMotorF, rightMotorM, rightMotorB},
  3.25,
  (36.0/48.0),
  360,
  16,
  2.757,
  -3.09375,
  6,
  2.757,
  5.5
);

void setDefaultConstants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.set_drive_constants(11, 1.4, 0, 10, 0);
  chassis.set_heading_constants(6, .4, 0, 1, 0);
  chassis.set_turn_constants(12, .33, .025, 2.96, 10);

  // Each exit condition set is in the form (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1.5, 25, 2000);
  chassis.set_turn_exit_conditions(4, 30, 1000);
}

void setDefaultOdomConstants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.set_drive_constants(5, 1.5, 0, 10, 0);
  chassis.set_heading_constants(7, .6, 0, 1, 0);
  chassis.set_turn_constants(8, .2, .03, .5, 15);

  // Each exit condition set is in the form (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(3, 300, 5000);
  chassis.set_turn_exit_conditions(3, 300, 3000);
}