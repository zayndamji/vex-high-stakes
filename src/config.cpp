#include "config.h"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::Motor leftMotorF(-1, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorM(-2, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorB(-3, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::Motor rightMotorF(4, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorM(5, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorB(6, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::IMU inertial(7);

Drive chassis(
  drive_setup::TANK_TWO_ROTATION,
  {leftMotorF, leftMotorM, leftMotorB},
  {rightMotorF, rightMotorM, rightMotorB},
  3.2,
  0.6,
  360,
  9,
  6,
  0,
  10,
  0,
  0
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
  chassis.set_drive_constants(8, 1.5, 0, 10, 0);
  chassis.set_heading_constants(6, .4, 0, 1, 0);
  chassis.set_turn_constants(8, .2, .03, .5, 15);

  // Each exit condition set is in the form (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(3, 300, 5000);
  chassis.set_turn_exit_conditions(3, 300, 3000);
}