#include "config.h"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::Motor leftMotorF(1,pros::E_MOTOR_GEAR_BLUE, true, pros::E_MOTOR_ENCODER_DEGREES); // new 10
pros::Motor leftMotorM(11,pros::E_MOTOR_GEAR_BLUE, true, pros::E_MOTOR_ENCODER_DEGREES); // new 9
pros::Motor leftMotorT(13,pros::E_MOTOR_GEAR_BLUE, true, pros::E_MOTOR_ENCODER_DEGREES); // new 9
pros::Motor leftMotorB(12,pros::E_MOTOR_GEAR_BLUE, true, pros::E_MOTOR_ENCODER_DEGREES); // new 1

pros::Motor rightMotorF(10,pros::E_MOTOR_GEAR_BLUE, false, pros::E_MOTOR_ENCODER_DEGREES); // new 12 
pros::Motor rightMotorM(20,pros::E_MOTOR_GEAR_BLUE, false, pros::E_MOTOR_ENCODER_DEGREES);
pros::Motor rightMotorT(19,pros::E_MOTOR_GEAR_BLUE, false, pros::E_MOTOR_ENCODER_DEGREES);
pros::Motor rightMotorB(18,pros::E_MOTOR_GEAR_BLUE, false, pros::E_MOTOR_ENCODER_DEGREES); // new 11

pros::IMU inertial(3);

Chassis chassis(NO_TRACKER_YES_ODOM, {leftMotorF, leftMotorM, leftMotorT, leftMotorB}, {rightMotorF, rightMotorM, rightMotorT, rightMotorB}, 3.2, 0.6, 360, 6, 0, 0, 0);

pros::Motor cataMotor(6,pros::E_MOTOR_GEAR_RED, false, pros::E_MOTOR_ENCODER_DEGREES);
pros::Motor intakeMotor(14,pros::E_MOTOR_GEAR_GREEN, false, pros::E_MOTOR_ENCODER_DEGREES);

pros::Distance poleDistanceSensor(16);

Catapult catapult(&cataMotor);
Intake intake(&intakeMotor);

pros::ADIDigitalOut climbArm('E');
pros::ADIDigitalOut wingR('C');
pros::ADIDigitalOut wingL('D');
pros::ADIDigitalOut rightClimbLift('B');
pros::ADIDigitalOut leftClimbLift('A');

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