#include "main.h"

const AllianceColor color = RED;
const AutonType autonType = NEGATIVE;
const MatchType matchType = SKILLS;
const RiskLevel riskLevel = SAFE;
const bool withAllianceStake = true;

#define LEFT_MOTOR_PORT_F -1
#define LEFT_MOTOR_PORT_M -2
#define LEFT_MOTOR_PORT_B -3

pros::MotorGroup leftMotors{{LEFT_MOTOR_PORT_F, LEFT_MOTOR_PORT_M, LEFT_MOTOR_PORT_B},
                            pros::MotorGears::blue,
                            pros::MotorUnits::degrees};

#define RIGHT_MOTOR_PORT_F 4
#define RIGHT_MOTOR_PORT_M 5
#define RIGHT_MOTOR_PORT_B 6

pros::MotorGroup rightMotors{{RIGHT_MOTOR_PORT_F, RIGHT_MOTOR_PORT_M, RIGHT_MOTOR_PORT_B},
                             pros::MotorGears::blue,
                             pros::MotorUnits::degrees};

#define VERTICAL_PORT 12
#define VERTICAL_WHEEL_DIAMETER 1.99
#define VERTICAL_DISTANCE -0.875

pros::Rotation vertical{VERTICAL_PORT};
TrackingWheel verticalWheel{&vertical, VERTICAL_WHEEL_DIAMETER, VERTICAL_DISTANCE};

#define HORIZONTAL_PORT 13
#define HORIZONTAL_WHEEL_DIAMETER 1.99
#define HORIZONTAL_DISTANCE -3.25

pros::Rotation horizontal{HORIZONTAL_PORT};
TrackingWheel horizontalWheel{&horizontal, HORIZONTAL_WHEEL_DIAMETER, HORIZONTAL_DISTANCE};

#define IMU_PORT 11

Inertial imu{IMU_PORT, 360.27074483039};

#define FRONT_DISTANCE_PORT 18

pros::Distance front_distance{FRONT_DISTANCE_PORT};
DistanceOdometry distanceOdometry{front_distance};

const bool mirrored = color == BLUE;

Odometry twoWheelOdometry{verticalWheel, horizontalWheel, imu, distanceOdometry};

PID lateralPID{9, 0, 44};
PID curvePID{3.9, 0, 30};
// 2, 9 (.4 degrees off with 45 deg turn)
// 2.1, 9.2 (.2 deg off with 45 deg turn)
// 2.3, 0 (.5 deg off with 45 deg turn)
PID angularPID{2.1, 0, 9};

ExitCondition angularSmallExit{
    5,   // small error range, in degrees
    100, // small error range timeout, in milliseconds
};
ExitCondition angularLargeExit{
    10, // large error range, in degrees
    200 // large error range timeout, in milliseconds
};
ExitCondition lateralSmallExit{0.5, 300};
ExitCondition lateralLargeExit{2, 600};

const float trackWidth = 12.125;
const float wheelDiameter = 2.75;
const float rpm = 450;
const float slew = 10;

Chassis chassis{
    leftMotors,       rightMotors,      trackWidth,       wheelDiameter, rpm,
    twoWheelOdometry, lateralPID,       curvePID,         angularPID,    lateralLargeExit,
    lateralSmallExit, angularLargeExit, angularSmallExit, slew,          mirrored};

#define INTAKE_PORT -8
#define INTAKE_OPTICAL_PORT 14
#define INTAKE_PISTON_PORT 'D'

pros::MotorGroup intakeMotors{{INTAKE_PORT}, pros::MotorGears::blue, pros::MotorUnits::degrees};
pros::Optical intakeOptical{INTAKE_OPTICAL_PORT};
pros::adi::Pneumatics intakePiston{INTAKE_PISTON_PORT, false};
Intake intake{intakeMotors, intakeOptical, intakePiston, color};

bool intake_piston_enabled = false;

void toggle_intake_piston() { toggle_intake_piston(!intake_piston_enabled); }

void toggle_intake_piston(bool enabled) {
  intake_piston_enabled = enabled;
  intakePiston.set_value(enabled);
}

#define ARM_PORT_1 10
#define ARM_PORT_2 -20
#define ARM_ROTATION_PORT -9

pros::MotorGroup armMotors{
    {ARM_PORT_1, ARM_PORT_2}, pros::MotorGears::green, pros::MotorUnits::degrees};
pros::Rotation armRotation{ARM_ROTATION_PORT};
Arm arm{armMotors, armRotation, intake};

#define CLAMP_PORT 'F'

pros::adi::Pneumatics clamp{CLAMP_PORT, false};
bool clamp_enabled = false;

void toggle_clamp() { toggle_clamp(!clamp_enabled); }

void toggle_clamp(bool enabled) {
  clamp_enabled = enabled;
  clamp.set_value(enabled);
}

#define DOINKER_PORT 'H'

pros::adi::Pneumatics doinker{DOINKER_PORT, false};
bool doinker_enabled = false;

void toggle_doinker() { toggle_doinker(!doinker_enabled); }

void toggle_doinker(bool enabled) {
  doinker_enabled = enabled;
  doinker.set_value(enabled);
}

#define ODOM_LIFT_PORT 'B'

pros::adi::Pneumatics odom_lift{ODOM_LIFT_PORT, false};
bool odom_lift_enabled = false;

void toggle_odom_lift() { toggle_odom_lift(!odom_lift_enabled); }

void toggle_odom_lift(bool enabled) {
  odom_lift_enabled = enabled;
  odom_lift.set_value(enabled);
}