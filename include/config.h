#pragma once

#include "main.h"
#include "pros/rotation.hpp"

extern pros::Controller controller;

extern pros::Optical optical;
extern pros::Distance front_distance;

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
extern bool stop_intake_when_ring_detected;
extern bool color_sort_on;

extern Arm arm;

void toggle_clamp();
void toggle_clamp(bool new_state);

void toggle_doinker();
void toggle_doinker(bool new_state);

void toggle_odom_lift();
void toggle_odom_lift(bool new_state);

// extern bool intakeRiserState;
// void toggle_intake_riser();
// void toggle_intake_riser(bool new_state);

double metersToInches(double m);
double inchesToMeters(double in);

// extern pros::Vision vision;
// extern pros::vision_signature_s_t NEUTRAL_STAKE;