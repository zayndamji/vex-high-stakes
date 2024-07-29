#include "config.h"
#include "drive.h"
#include "main.h"
#include "pros/rtos.hpp"
#include "selector.h"

void autonSquareTest() {
	inertial.set_heading(0);
	chassis.setPose(0, 0, 0);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	chassis.moveToPoint(0, 22, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 0.5});
	chassis.turnToPoint(24, 24, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	chassis.moveToPoint(22, 24, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 0.5});
	chassis.turnToPoint(24, 0, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	chassis.moveToPoint(24, 2, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 0.5});
	chassis.turnToPoint(0, 0, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	chassis.moveToPoint(0, 0, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 0.5});
	chassis.turnToHeading(0, 100000, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
}

void autonFullFieldTest() {
	inertial.set_heading(90);
	chassis.setPose(-40, -54, 90);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	while (true) {
		chassis.moveToPose(0, -48, 90, 5000);
		chassis.moveToPose(36, -24, 45, 5000);
		chassis.moveToPose(48, 0, 0, 5000);
		chassis.moveToPose(36, 24, 315, 5000);
		chassis.moveToPose(0, 48, 285, 5000);
		chassis.moveToPose(-36, 24, 235, 5000);
		chassis.moveToPose(-48, 0, 195, 5000);
		chassis.moveToPose(-36, -24, 135, 5000);
		// moveTo(25.79, -32.702, 5000);
		// moveTo(47.08, 0.752, 5000);
		// moveTo(31.32, 40.842, 5000);
		// moveTo(-22.594, 40.566, 5000);
		// moveTo(-42.501, 18.447, 5000);
		// moveTo(-47.201, -12.796, 5000);
		// moveTo(-26.465, -45.144, 5000);
	}
}

void auton1() {
	// setup auton
	setPosition(-50, 24, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto mobile goal 1
	moveToPoint(-24, 24, {.forwards = false, .maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(16);
	toggle_clamp();
	chassis.waitUntilDone();

	// turn towards ring 1, turn on intake, and intake the ring
	turnToPoint(-24, 48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 45, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false, 500);
	pros::delay(300);

	// turn and drive to ring 2, wait there to intake
	turnToPoint(-12, 45, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-12, 45, {.maxSpeed = 30, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);

	// turn and drive to ring 3, wait there to intake
	moveToPoint(-24, 45, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-10, 51, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);

	// go towards ring 5 and unclamp goal
	moveToPoint(-44, 28, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-48, 0, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();

	// intake top ring on ring stack 5 using intake riser
	toggle_intake_riser();
	moveToPoint(-48, 2, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake_riser();

	// turn towards alliance stake and get very close
	intakeRiserState = true;
	turnToPoint(-72, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = false;
	toggle_intake(true);
	toggle_clamp();
	moveToPose(-61, 0, 90, {.forwards = false, .lead = 0.2, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// use voltage control for last part of movement
	toggle_intake(true);
	leftMotorGroup.move(-20);
	rightMotorGroup.move(-20);
	pros::delay(1200);
	toggle_intake(true);

	if (matchType == 0) {
		// contact ladder
		moveToPose(-11, 13, 135, {.lead = 0.2, .maxSpeed = 127, .minSpeed = 20, .earlyExitRange = 1});
		leftMotorGroup.move(20);
		rightMotorGroup.move(20);
		pros::delay(600);
		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
	} else {
		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
	}
}

void auton1Elims() {
	// setup auton
	setPosition(-50, 24, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto mobile goal 1
	moveToPoint(-25, 24, {.forwards = false, .maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(16);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake ring 3
	turnToPoint(-11, 41, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-11, 41, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	turnToHeading(55, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);

	// intake ring 2
	turnToPoint(-10, 48, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	moveToPoint(-10, 48, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	turnToHeading(70, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);

	// intake ring 1
	moveToPoint(-24, 24, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-24, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 46, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

	// go towards ring 5 and unclamp goal
	moveToPoint(-43, 28, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	turnToPoint(-48, 0, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

	// intake top ring on ring stack 5 using intake riser
	toggle_intake_riser();
	moveToPoint(-48, 2, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake_riser();

	// turn towards alliance stake and get very close
	intakeRiserState = true;
	turnToPoint(-59, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = false;
	toggle_clamp();
	moveToPoint(-59, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	turnToHeading(90, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// use voltage control for last part of movement
	toggle_intake(true);
	leftMotorGroup.move(-60);
	rightMotorGroup.move(-60);
	pros::delay(700);
	toggle_intake(true);

	// knock down stack
	moveToPoint(-24, 58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToHeading(290, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_doinker();
	leftMotorGroup.move(127);
	rightMotorGroup.move(127);
	pros::delay(900);
	turnToHeading(215, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
}

void auton2() {
	// setup auton
	setPosition(-50, -24, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto goal M2
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1.5});
	chassis.waitUntil(14);
	toggle_clamp();
	chassis.waitUntilDone();
	
	// turn and intake ring 9
	turnToPoint(-24, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	pros::delay(300);
	moveToPoint(-24, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// drop goal M2
	turnToHeading(0, {.direction = lemlib::AngularDirection::CCW_COUNTERCLOCKWISE, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_clamp();
	toggle_intake(true);
	chassis.waitUntilDone();
	pros::delay(100);

	// clamp onto goal M3 and score ring 9
	turnToPoint(-5, -48, {.forwards = false, .maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	moveToPoint(-5, -48, {.forwards = false, .maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1}, true);
	chassis.waitUntil(15);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	// go towards alliance stake and drop goal
	moveToPoint(-43, -28, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-47, 2, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();

	// intake ring 5
	toggle_intake_riser();
	moveToPoint(-47, 2, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake_riser();

	// push ring out of the way
	intakeRiserState = true;
	moveToPoint(-47, -1, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-54, -1, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-54, -1, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = false;
	toggle_intake(true);
	turnToHeading(120, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToHeading(90, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// score on alliance stake using voltage control
	toggle_clamp();
	leftMotorGroup.move(-40);
	rightMotorGroup.move(-40);
	pros::delay(500);
	toggle_intake(true);
	pros::delay(900);

	if (matchType == 0) {
		toggle_intake(true);
		moveToPoint(-22, -22, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		turnToPoint(-11, -11, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-11, -11, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	} else {
		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
	}
}

void soloAutonWinPoint() {
	// setup auton
	setPosition(-62, 24, 0);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// curve into partner robot and intake their preload
	moveToPoint(-59, 43, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true, 1000);
	pros::delay(100);
	toggle_intake(true);
	pros::delay(400);
	toggle_intake(true);
	chassis.waitUntilDone();

	// clamp onto mobile goal 1
	moveToPose(-24, 24, 270, {.forwards = false, .lead = 0.3, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(32);
	toggle_clamp();
	chassis.waitUntilDone();

	// turn towards and intake ring 1
	turnToHeading(350, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	pros::delay(1200);
	moveToPoint(-25, 45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);

	// move towards ring stack 5 and intake top ring
	moveToPoint(-47, 28, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-50, 0, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	toggle_intake_riser();
	moveToPoint(-50, 0, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake_riser();
	
	// pick up mobile goal 2 and score ring
	intakeRiserState = true;
	turnToPoint(-24, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = false;
	toggle_intake(true);
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(27);
	toggle_clamp();
	chassis.waitUntilDone();

	// pick up ring 9
	turnToPoint(-24, -45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-24, -45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1200);
	
	// turn towards ladder
	turnToPoint(-15, -12, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	toggle_intake(true);

	if (matchType == 0) {
		// contact ladder
		moveToPoint(-12, -12, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	}
}

void skills() {
	setPosition(-58, -3, 90);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	toggle_clamp();
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(500);
	toggle_intake(true);
	pros::delay(500);

	moveToPoint(-24, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	turnToPoint(-48, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-48, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(20);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	moveToPoint(-24, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-56, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-43, -48, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);
	moveToPoint(-56, -48, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1000);
	
	turnToPoint(-48, -56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, -56, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(0, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(0, -58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	moveToPose(-54, -54, 45, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-60);
	rightMotorGroup.move(-60);
	pros::delay(800);

	moveToPoint(-48, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-48, 24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPose(-48, 24, 180, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(200);

	turnToPoint(-48, 56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 43, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);
	moveToPoint(-48, 56, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1000);

	turnToPoint(-56, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-56, 46, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);
	turnToPoint(-24, 48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1000);
	turnToPoint(-24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);

	moveToPose(-54, 54, 135, {.forwards = false, .lead = 0.3, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(800);

	moveToPoint(0, 58, {.maxSpeed = 80, .minSpeed = 80, .earlyExitRange = 1});
	pros::delay(100);
	toggle_intake(true);
	turnToPoint(26, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(26, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(300);
	toggle_intake(true);
	chassis.waitUntilDone();
	pros::delay(100);
	toggle_intake(true);

	turnToPoint(47, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(47, 0, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(300);

	turnToPoint(24, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	pros::delay(1000);
	moveToPoint(24, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	turnToPoint(48, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);

	turnToPoint(53, -56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = true;
	moveToPoint(53, -56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	turnToHeading(295, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = false;
	toggle_intake(true);
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-40);
	rightMotorGroup.move(-40);
	pros::delay(1000);
	leftMotorGroup.move(60);
	rightMotorGroup.move(60);
	pros::delay(400);

	moveToPoint(45, -1, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	turnToHeading(270, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(61, 2, {.forwards = false, .maxSpeed = 60, .minSpeed = 5, .earlyExitRange = 1});
	turnToHeading(270, {.maxSpeed = 60, .minSpeed = 5, .earlyExitRange = 1});
	toggle_clamp();
	leftMotorGroup.move(-40);
	rightMotorGroup.move(-40);
	pros::delay(300);
	toggle_intake(true);
	pros::delay(2000);

	moveToPoint(57, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	toggle_intake(true);
	turnToPoint(63, 48, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(63, 48, {.forwards = false, .maxSpeed = 80, .minSpeed = 60, .earlyExitRange = 1});
	leftMotorGroup.move(-25);
	rightMotorGroup.move(-25);
	pros::delay(1700);

	toggle_climb();
	moveToPose(6, 6, 225, {.lead = 0.2, .maxSpeed = 80, .minSpeed = 20, .earlyExitRange = 1});
	toggle_odom_lift();
	toggle_climb();
}

void autonTest() { }