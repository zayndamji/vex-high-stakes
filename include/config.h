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
extern pros::Motor rightIntake;
extern int intakeDirection;

void toggle_intake(bool forwards);
void toggle_clamp();
void toggle_clamp(bool new_state);

void toggle_climb();
void toggle_climb(bool new_state);

void toggle_doinker();
void toggle_doinker(bool new_state);

void toggle_odom_lift();
void toggle_odom_lift(bool new_state);

void toggle_intake_riser();
void toggle_intake_riser(bool new_state);

double metersToInches(double m);
double inchesToMeters(double in);

void lvgl_screen_init();
void refresh_all_buttons();

typedef struct {
  lv_obj_t * button;
  lv_obj_t * label;
  lv_style_t * style;
} lvgl_button;

extern std::vector<lvgl_button> button_map;
extern lv_obj_t * stats_label;

extern int color;
extern int autonType;
extern int matchType;