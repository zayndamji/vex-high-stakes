#include "main.h"

#define COLOR RED

#define LEFT_MOTOR_PORT_F -1
#define LEFT_MOTOR_PORT_M 2
#define LEFT_MOTOR_PORT_B -3

pros::MotorGroup leftMotors {{ LEFT_MOTOR_PORT_F, LEFT_MOTOR_PORT_M, LEFT_MOTOR_PORT_B }, pros::MotorGears::blue, pros::MotorUnits::degrees};

#define RIGHT_MOTOR_PORT_F 13
#define RIGHT_MOTOR_PORT_M -12
#define RIGHT_MOTOR_PORT_B 11

pros::MotorGroup rightMotors {{ RIGHT_MOTOR_PORT_F, RIGHT_MOTOR_PORT_M, RIGHT_MOTOR_PORT_B }, pros::MotorGears::blue, pros::MotorUnits::degrees};

#define VERTICAL_PORT 17
#define VERTICAL_DISTANCE -1.3125

pros::Rotation vertical { VERTICAL_PORT };
TrackingWheel verticalWheel { &vertical, 2.75, VERTICAL_DISTANCE };

#define HORIZONTAL_PORT 19
#define HORIZONTAL_DISTANCE -2.375

pros::Rotation horizontal { HORIZONTAL_PORT };
TrackingWheel horizontalWheel { &horizontal, 2.75, HORIZONTAL_DISTANCE };

#define IMU_PORT 4

pros::IMU imu { IMU_PORT };

Odometry twoWheelOdometry { verticalWheel, horizontalWheel, imu };

PID lateralPID { 9, 0, 40 };
PID angularPID { 3.9, 0, 30 };

ExitCondition lateralExit { 6, 500 };
ExitCondition angularExit { 10, 200 };

#define TRACK_WIDTH 13.0625
#define DRIVETRAIN_WHEEL_DIAMETER 2.75
#define DRIVE_RPM 450
#define SLEW 20

Chassis chassis {
  leftMotors, rightMotors,
  TRACK_WIDTH, DRIVETRAIN_WHEEL_DIAMETER, DRIVE_RPM,
  twoWheelOdometry,
  lateralPID, angularPID,
  lateralExit, angularExit,
  SLEW
};

#define INTAKE_PORT 15
#define INTAKE_OPTICAL_PORT 14
#define INTAKE_PISTON_PORT 'A'

pros::MotorGroup intakeMotors { { INTAKE_PORT }, pros::MotorGears::blue, pros::MotorUnits::degrees };
pros::Optical intakeOptical { INTAKE_OPTICAL_PORT };
pros::adi::Pneumatics intakePiston { INTAKE_PISTON_PORT, false };
Intake intake { intakeMotors, intakeOptical, intakePiston, COLOR };