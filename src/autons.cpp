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
	// test code for corner
	// setPosition(0, 0, 0);
	// toggle_clamp();
	// pros::delay(1000);
	// toggle_intake(true);
	// moveToPoint(0, 28, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, false, 4000);
	// pros::delay(500);
	// moveToPoint(0, 0, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	// pros::delay(100000);

	// setup auton 7.25 Y, -7.5 X
	setPosition(-55.5, 31.25, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto mobile goal 1
	moveToPoint(-42, 31.25, {.forwards = false, .maxSpeed = 127, .minSpeed = 30, .earlyExitRange = 1.5});
	turnToPoint(-26, 26, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-26, 26, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1.5});
	chassis.waitUntil(13);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake ring 3
	turnToPoint(-12, 41, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-12, 41, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToHeading(55, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-12, 41, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5}, false, 300);

	// intake ring 2
	turnToPoint(-10, 52, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	intakeRiserState = true;
	moveToPoint(-10, 52, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	pros::delay(500);

	// intake ring 1
	moveToPoint(-24, 30, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	intakeRiserState = false;
	turnToPoint(-24, 46, {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 2});
	moveToPoint(-24, 46, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});

	// go towards ring 5 and unclamp goal
	moveToPoint(-44.5, 29, {.forwards = false, .maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
	if (withAllianceStake) toggle_clamp();

	if (withAllianceStake) {
		turnToPoint(-47, 5.5, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});

		// intake ring 5
		toggle_intake_riser();
		moveToPoint(-47, 5.5, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(550);
		toggle_intake_riser();
		intakeRiserState = true;
		chassis.waitUntilDone();

		// push ring out of the way
		turnToPoint(-52, 8, {.forwards = false, .maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-52, 8, {.forwards = false, .maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(300);
		toggle_intake(true);
		intakeRiserState = false;
		chassis.waitUntilDone();

		turnToPoint(-56, 1, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, -8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, -0.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(90, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

		// score on alliance stake using voltage control
		toggle_clamp();
		leftMotorGroup.move(-40);
		rightMotorGroup.move(-40);
		pros::delay(500);
		leftMotorGroup.move(-20);
		rightMotorGroup.move(-20);
		toggle_intake(true);
		pros::delay(500);
		toggle_clamp();
	}

	if (matchType == 1) {
		moveToPoint(-56, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		turnToPoint(-50, 26, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-50, 26, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
		chassis.waitUntil(24);
		toggle_clamp();
		chassis.waitUntilDone();

		moveToPoint(-50, 50, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(315, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		leftMotorGroup.move(80);
		rightMotorGroup.move(80);
		pros::delay(500);
		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
	} else {
		// contact ladder
		if (!withAllianceStake) turnToPoint(-21, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-26, 17, {.maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
		toggle_intake(true);
		if (!withAllianceStake) toggle_clamp();
		turnToHeading(135, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-16.5, 22, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false, 500);
		turnToHeading(135, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	}
}

void auton2() {
	// setup auton
	setPosition(-50, -24, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto goal M2
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(16);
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
	if (color == 1) {
		turnToPoint(-6, -48, {.forwards = false, .maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
		moveToPoint(-6, -48, {.forwards = false, .maxSpeed = 50, .minSpeed = 5, .earlyExitRange = 1}, true);
	} else {
		turnToPoint(-6, -46, {.forwards = false, .maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
		moveToPoint(-6, -46, {.forwards = false, .maxSpeed = 50, .minSpeed = 5, .earlyExitRange = 1}, true);
	}
	chassis.waitUntil(15);
	toggle_clamp();
	chassis.waitUntilDone();
	pros::delay(200);
	toggle_intake(true);

	if (color == 1) {
		turnToPoint(-12, -48, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
		moveToPoint(-12, -48,  {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	} else {
		turnToPoint(-12, -46, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
		moveToPoint(-12, -46, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	}

	// go towards alliance stake and drop goal
	moveToPoint(-46, -28, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-47, -4, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	if (withAllianceStake) toggle_clamp();

	if (withAllianceStake) {
		// intake ring 5
		toggle_intake_riser();
		moveToPoint(-47, -4, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
		toggle_intake_riser();

		// push ring out of the way
		intakeRiserState = true;
		turnToPoint(-52, -8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		intakeRiserState = false;
		toggle_intake(true);
		moveToPoint(-52, -8, {.forwards = false, .maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1});

		turnToPoint(-56, 8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, 8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, 2, {.maxSpeed = 40, .minSpeed = 5, .earlyExitRange = 1}, 500);
		turnToHeading(90, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

		// score on alliance stake using voltage control
		toggle_clamp();
		leftMotorGroup.move(-40);
		rightMotorGroup.move(-40);
		pros::delay(400);
		toggle_intake(true);
		pros::delay(1100);
	}

	if (matchType == 0) {
		// contact ladder
		if (!withAllianceStake) turnToPoint(-26, -22, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-26, -22, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1});
		toggle_intake(true);
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		if (!withAllianceStake) toggle_clamp();
		moveToPoint(-11, -11, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	} else {
		if (!withAllianceStake) {
			toggle_clamp();
			moveToPoint(-46, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		}
		
		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
	}
}

void soloAutonWinPoint() {
	// setup auton
	setPosition(-62, 24, 0);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// curve into partner robot and intake their preload
	moveToPoint(-57, 43, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true, 1000);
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
		moveToPoint(-13, -13, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	}
}

void skills() {
	// setup auton
	setPosition(-58, -3, 90);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// score preload on red alliance stake
	toggle_clamp();
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(500);
	toggle_intake(true);
	pros::delay(500);

	// intake ring 14
	moveToPoint(-24, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();

	// clamp onto mobile goal 4
	turnToPoint(-48, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-48, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(20);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	// intake and score rings 18, 17, 16
	moveToPoint(-24, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-56, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-43, -48, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);
	moveToPoint(-56, -48, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1000);
	
	// intake and score rings 22, 23
	turnToPoint(-48, -56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, -56, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(0, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(0, -58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// place mobile goal 4 in corner
	moveToPose(-54, -54, 45, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-60);
	rightMotorGroup.move(-60);
	pros::delay(800);

	// clamp onto mobile goal 1
	moveToPoint(-48, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-48, 24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPose(-48, 24, 180, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(200);

	// score rings 6, 2 on mobile goal 1
	turnToPoint(-48, 56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 43, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);
	moveToPoint(-48, 56, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1000);

	// score rings 5, 7, 11 on mobile goal 1
	turnToPoint(-56, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-56, 46, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);
	turnToPoint(-24, 48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(1000);
	turnToPoint(-24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);

	// place mobile goal 1 in corner
	moveToPose(-54, 54, 135, {.forwards = false, .lead = 0.3, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(800);

	// intake and save rings 3, 8 for future scoring
	moveToPoint(0, 58, {.maxSpeed = 80, .minSpeed = 80, .earlyExitRange = 1});
	toggle_intake(true);
	turnToPoint(26, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(26, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(300);
	toggle_intake(true);
	chassis.waitUntilDone();
	pros::delay(50);
	toggle_intake(true);

	// clamp onto mobile goal 3
	turnToPoint(47, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(47, 0, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(300);

	// score rings 15, 19 on mobile goal 3
	turnToPoint(24, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	pros::delay(1000);
	moveToPoint(24, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// score ring 20 on mobile goal 3
	turnToPoint(48, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, -46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);
	moveToPoint(36, -46, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// intake and save ring 24 for future scoring
	turnToPoint(50, -56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = true;
	moveToPoint(50, -56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// place mobile goal 3 in corner
	turnToHeading(290, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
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

	// score ring 24 on blue alliance stake
	moveToPoint(45, -1, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	turnToHeading(270, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(61, 0.5, {.forwards = false, .maxSpeed = 60, .minSpeed = 5, .earlyExitRange = 1});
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
	turnToPoint(61, 48, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(61, 48, {.forwards = false, .maxSpeed = 80, .minSpeed = 60, .earlyExitRange = 1});
	leftMotorGroup.move(-25);
	rightMotorGroup.move(-25);
	pros::delay(1700);

	// toggle_climb();
	// moveToPose(5, 5, 225, {.lead = 0.2, .maxSpeed = 80, .minSpeed = 20, .earlyExitRange = 1});
	// toggle_odom_lift();
	// toggle_climb();
}

void autonTest() { }