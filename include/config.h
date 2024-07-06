#pragma once

#include "main.h"
#include "lemlib/api.hpp"

extern pros::Controller controller;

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
void toggle_clamp();
void toggle_clamp(bool new_state);

double metersToInches(double m);
double inchesToMeters(double in);

void lvgl_screen_init();