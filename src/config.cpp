#include "config.h"
#include "main.h"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::Optical optical(2);

pros::Motor leftMotorF(-13, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorM(12, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor leftMotorB(-11, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

pros::Motor rightMotorF(18, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor rightMotorM(-19, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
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

pros::IMU inertial(21);

pros::Rotation horizontalEncoder(14);
pros::Rotation verticalEncoder(15);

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

// OLD ROBOT (Robot 1)
// 2.0 13.0
// 2.5 20.0
// 3.0 28.0
// 3.5 32.0
// 3.7 35.0
// 4.0 30.0
// all the above numbers are fake except for the last 2

// NEW ROBOT (Robot 1.5)
// 4.0 30.0 DOESNT WORK
// 3.7 28.0 DOESNT WORK
// 3.5 28.0 WORKS
// 3.7 32.0 DOESNT WORK
// 3.6 30.0 WORKS
// 3.7 31.0 DOESNT WORK
// 3.7 33.0 DOESNT WORK
// 3.7 30.0 WORKS, but overshoots
lemlib::ControllerSettings angularController(3.5, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              28, // derivative gain (kD)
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

// pros::GPS leftGPS(1, inchesToMeters(-3), inchesToMeters(6.5));
// pros::GPS rightGPS(9, inchesToMeters(0.25), inchesToMeters(6.5));

pros::Motor intakeLeft(2, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::Motor intakeRight(-9, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::MotorGroup intake({ intakeLeft.get_port(), intakeRight.get_port() }, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

int intakeDirection = 0;
void toggle_intake(bool forwards) {
  // press R1 to toggle intake forward
	if (forwards && intakeDirection != 1) {
    intake.move(127);
		intakeDirection = 1;
		return;
	}

  // press L1 to toggle intake reverse
	if (!forwards && intakeDirection != -1) {
    intake.move(-127);
		intakeDirection = -1;
		return;
	}

	intakeDirection = 0;
  intake.move(0);
}

pros::adi::Pneumatics clamp('A', false);
bool clamp_state = false;
void toggle_clamp() {
  toggle_clamp(!clamp_state);
}
void toggle_clamp(bool new_state) {
  clamp_state = new_state;
  clamp.set_value(clamp_state);
}

// pros::adi::Pneumatics intakeRiser('C', false);
// bool intakeRiserState = false;
// void toggle_intake_riser() {
//   intakeRiser.toggle();
//   intakeRiserState = !intakeRiserState;
// }
// void toggle_intake_riser(bool new_state) {
//   intakeRiser.set_value(new_state);
//   intakeRiserState = new_state;
// }

pros::adi::Pneumatics hood('C', false);
bool hood_state = false;
void toggle_hood() {
  toggle_hood(!hood_state);
}
void toggle_hood(bool new_state) {
  hood_state = new_state;
  hood.set_value(hood_state);
}

// pros::adi::Pneumatics doinker('B', false);
// void toggle_doinker() {
//   doinker.toggle();
// }
// void toggle_doinker(bool new_state) {
//   doinker.set_value(new_state);
// }

pros::adi::Pneumatics arm('B', false);
bool arm_state = false;
void toggle_arm() {
  toggle_arm(!arm_state);
}
void toggle_arm(bool new_state) {
  arm_state = new_state;
  arm.set_value(arm_state);
}
