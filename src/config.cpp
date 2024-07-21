#include "config.h"
#include "main.h"
#include "lemlib/api.hpp"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::Motor leftMotorF(-11, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorM(-12, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorB(-13, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::Motor rightMotorF(18, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorM(19, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorB(20, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::MotorGroup leftMotorGroup {{ leftMotorF.get_port(), leftMotorM.get_port(), leftMotorB.get_port() }, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees};
pros::MotorGroup rightMotorGroup {{ rightMotorF.get_port(), rightMotorM.get_port(), rightMotorB.get_port() }, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees};

lemlib::Drivetrain drivetrain(&leftMotorGroup, // left motor group
                              &rightMotorGroup, // right motor group
                              13, // left to right wheel (center of wheel)
                              lemlib::Omniwheel::NEW_325, // using new 3.25" omnis
                              450, // drivetrain rpm is 450
                              2 // horizontal drift is 2
);

pros::IMU inertial(4);

pros::Rotation horizontalEncoder(21);
pros::Rotation verticalEncoder(-14);

lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEncoder, lemlib::Omniwheel::NEW_275, -2.125);
lemlib::TrackingWheel verticalTrackingWheel(&verticalEncoder, lemlib::Omniwheel::NEW_275, 0.375); // 6.125 from right side

lemlib::OdomSensors sensors(&verticalTrackingWheel, // vertical tracking wheel 1, set to null
                            nullptr, // vertical tracking wheel 2, set to nullptr as we are using IMEs
                            &horizontalTrackingWheel, // horizontal tracking wheel 1
                            nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
                            &inertial // inertial sensor
);

// 7.0 10.0
// 7.5 15.0
// 8.0 22.0
// 8.5 30.0
// 9.0 38.0
// 9.5 44.0
lemlib::ControllerSettings lateralController(9.5, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              44, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              20 // maximum acceleration (slew)
);

// 2.0 13.0
// 2.5 20.0
// 3.0 28.0
// 3.5 32.0
// 3.7 35.0
// all the above numbers are fake except for the last one
lemlib::ControllerSettings angularController(4.0, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              30, // derivative gain (kD)
                                              0, // anti windup
                                              5, // small error range, in degrees
                                              100, // small error range timeout, in milliseconds
                                              10, // large error range, in degrees
                                              200, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateralController, // lateral PID settings
                        angularController, // angular PID settings
                        sensors // odometry sensors
);

// pros::GPS leftGPS(8, inchesToMeters(-3.25), inchesToMeters(4.75));
// pros::GPS rightGPS(14, inchesToMeters(3.25), inchesToMeters(4.75));

pros::Motor intake(7, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightIntake(-5, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

int intakeDirection = 0;
void toggle_intake(bool forwards) {
  // press R1 to toggle intake forward
	if (forwards && intakeDirection != 1) {
    intake.move(127);
    rightIntake.move(127);
		intakeDirection = 1;
		return;
	}

  // press L1 to toggle intake reverse
	if (!forwards && intakeDirection != -1) {
		intake.move(-127);
    rightIntake.move(-127);
		intakeDirection = -1;
		return;
	}

	intake.move(0);
  rightIntake.move(0);
	intakeDirection = 0;
}

pros::adi::Pneumatics clamp('H', false);
void toggle_clamp() {
  clamp.toggle();
}
void toggle_clamp(bool new_state) {
  clamp.set_value(new_state);
}

pros::adi::Pneumatics intakeRiser('G', false);
void toggle_intake_riser() {
  intakeRiser.toggle();
}
void toggle_intake_riser(bool new_state) {
  intakeRiser.set_value(new_state);
}

pros::adi::Pneumatics climb('F', false);
void toggle_climb() {
  climb.toggle();
}
void toggle_climb(bool new_state) {
  climb.set_value(new_state);
}

pros::adi::Pneumatics doinker('E', false);
void toggle_doinker() {
  doinker.toggle();
}
void toggle_doinker(bool new_state) {
  doinker.set_value(new_state);
}

pros::adi::Pneumatics odomLift('D', false);
void toggle_odom_lift() {
  odomLift.toggle();
}
void toggle_odom_lift(bool new_state) {
  odomLift.set_value(new_state);
}
