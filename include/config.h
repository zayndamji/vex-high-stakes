#pragma once

#include "main.h"
#include "pros/rotation.hpp"

extern pros::Controller controller;

// extern pros::Optical optical;

extern pros::Motor leftMotorF;
extern pros::Motor leftMotorM;
extern pros::Motor leftMotorB;

extern pros::Motor rightMotorF;
extern pros::Motor rightMotorM;
extern pros::Motor rightMotorB;

extern pros::MotorGroup leftMotorGroup;
extern pros::MotorGroup rightMotorGroup;

extern pros::IMU inertial;

extern pros::Rotation horizontalEncoder;
extern pros::Rotation verticalEncoder;

extern lemlib::Chassis chassis;

// extern pros::GPS leftGPS;
// extern pros::GPS rightGPS;

extern pros::Motor intake;
extern int intakeDirection;
void toggle_intake(bool forwards);

extern pros::Motor arm;
extern pros::Rotation armEncoder;
extern int auto_arm_state;

void toggle_clamp();
void toggle_clamp(bool new_state);

void toggle_hood();
void toggle_hood(bool new_state);

// void toggle_doinker();
// void toggle_doinker(bool new_state);

void toggle_arm();
void toggle_arm(bool new_state);

// extern bool intakeRiserState;
// void toggle_intake_riser();
// void toggle_intake_riser(bool new_state);

double metersToInches(double m);
double inchesToMeters(double in);