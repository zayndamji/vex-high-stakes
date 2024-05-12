/**
 * \file config.h
 */

#ifndef _GT_CONFIG_H_
#define _GT_CONFIG_H_

#include "main.h"
#include "chassis.h"

extern pros::Controller controller;

extern pros::Motor leftMotorF;
extern pros::Motor leftMotorM;
extern pros::Motor leftMotorB;

extern pros::Motor rightMotorF;
extern pros::Motor rightMotorM;
extern pros::Motor rightMotorB;

extern pros::IMU inertial;
extern pros::Distance poleDistanceSensor;

extern pros::Motor cataMotor;
extern pros::Motor intakeMotor;

extern pros::ADIDigitalOut climbArm;
extern pros::ADIDigitalOut wingR;
extern pros::ADIDigitalOut wingL;
extern pros::ADIDigitalOut rightClimbLift;
extern pros::ADIDigitalOut leftClimbLift;

extern Chassis chassis;
extern Catapult catapult;
extern Intake intake;
void setDefaultConstants();
void setDefaultOdomConstants();

#endif // _GT_CONFIG_H_