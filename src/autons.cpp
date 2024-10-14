#include "config.h"
#include "drive.h"
#include "lemlib/chassis/chassis.hpp"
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
	moveToPoint(-10, 52, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	pros::delay(500);

	// intake ring 1
	moveToPoint(-24, 30, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-24, 46, {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 2});
	moveToPoint(-24, 46, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});

	if (withAllianceStake) {
		// go towards ring 5 and unclamp goal
		moveToPoint(-44.5, 29, {.forwards = false, .maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
		toggle_clamp();

		turnToPoint(-48.5, 5.5, {.maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});

		// intake ring 5
		toggle_intake_riser();
		moveToPoint(-48.5, 5.5, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(850);
		toggle_intake_riser();
		chassis.waitUntilDone();

		// push ring out of the way
		turnToPoint(-52, 8, {.forwards = false, .maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});
		toggle_intake(true);
		moveToPoint(-52, 8, {.forwards = false, .maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});

		turnToPoint(-56, 1, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, -8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, -1.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(90, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

		// score on alliance stake using voltage control
		toggle_clamp();
		leftMotorGroup.move(-40);
		rightMotorGroup.move(-40);
		pros::delay(500);
		leftMotorGroup.move(-20);
		rightMotorGroup.move(-20);
		toggle_intake(true);
		pros::delay(800);
		toggle_clamp();
	}

	if (matchType == 1) {
		if (withAllianceStake) {
			moveToPoint(-51, 0, {.maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
			turnToPoint(-50, 35, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-50, 35, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
			chassis.waitUntil(30);
			toggle_clamp();
			chassis.waitUntilDone();
			toggle_intake(true);
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		} else {
			turnToPoint(-47.5, 50, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-47.5, 50, {.maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
			turnToPoint(-68, 68, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			leftMotorGroup.move(127);
			rightMotorGroup.move(127);
			pros::delay(150);
			leftMotorGroup.move(30);
			rightMotorGroup.move(30);
			pros::delay(1500);

			turnToPoint(-62, -62, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			// toggle_doinker();
			moveToPoint(-62, -62, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
			pros::delay(300);
			toggle_intake(true);
			chassis.waitUntilDone();

			// if (color == 0) {
			// 	turnToHeading(215, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

			// 	leftMotorGroup.move(80);
			// 	rightMotorGroup.move(80);
			// 	pros::delay(600);

			// 	turnToHeading(45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			// }
		}

		// auto_intake_on = false;
		// intake.move(90);
		// moveToPoint(-60, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		// moveToPoint(-60, -60, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		// auto_intake_on = true;
		// turnToHeading(225, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		// leftMotorGroup.move(40);
		// rightMotorGroup.move(40);
		// pros::delay(500);
		// leftMotorGroup.move(0);
		// rightMotorGroup.move(0);
	} else {
		// contact ladder
		if (!withAllianceStake) turnToPoint(-21, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-26, 17, {.maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
		toggle_intake(true);
		if (!withAllianceStake) toggle_clamp();
		turnToHeading(135, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-15.5, 20, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false, 500);
		turnToHeading(135, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	}
}

void auton2New() {
	// setup auton -3.5 X, -7.5 degrees
	setPosition(-51.5, -60, 262.5);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	moveToPoint(-20, -54, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-6, -50, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-6, -50, {.forwards = false, .maxSpeed = 40, .minSpeed = 30, .earlyExitRange = 1}, true);
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();
	pros::delay(5000);
}

void auton2() {
	// setup auton -7.25 Y, -7.5 X
	setPosition(-55.5, -31.25, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto mobile goal 2
	moveToPoint(-42, -31.25, {.forwards = false, .maxSpeed = 127, .minSpeed = 30, .earlyExitRange = 1.5});
	turnToPoint(-26, -26, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-26, -26, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1.5});
	chassis.waitUntil(13);
	toggle_clamp();
	chassis.waitUntilDone();
	
	// turn and intake ring 9
	turnToPoint(-24, -43.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	pros::delay(300);
	moveToPoint(-24, -43.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// drop goal M2
	turnToHeading(90, {.maxSpeed = 127, .minSpeed = 80, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_clamp();
	toggle_intake(true);
	chassis.waitUntilDone();
	turnToHeading(0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(100);

	// clamp onto goal M3 and score ring 9
	turnToHeading(270, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	moveToPoint(-6, chassis.getPose().y, {.forwards = false, .maxSpeed = 50, .minSpeed = 5, .earlyExitRange = 1}, true);
	chassis.waitUntil(15.5);
	toggle_clamp();
	chassis.waitUntilDone();
	pros::delay(200);
	toggle_intake(true);

	moveToPoint(-12, chassis.getPose().y, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});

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
		toggle_intake(true);
		moveToPoint(-52, -8, {.forwards = false, .maxSpeed = 90, .minSpeed = 10, .earlyExitRange = 1});

		turnToPoint(-56, 8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, 8, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-56, 2.5, {.maxSpeed = 40, .minSpeed = 5, .earlyExitRange = 1});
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
	}

	if (matchType == 0) {
		// contact ladder
		if (!withAllianceStake) turnToPoint(-21, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-28, -15, {.maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
		toggle_intake(true);
		if (!withAllianceStake) toggle_clamp();
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-17, -17, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1}, false, 1000);
		turnToHeading(45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	} else {
		if (withAllianceStake) {
			toggle_clamp();
			moveToPoint(-52, 0, {.maxSpeed = 100, .minSpeed = 10, .earlyExitRange = 1});
			turnToPoint(-52, -32, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-52, -32, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
			chassis.waitUntil(28);
			toggle_clamp();
			chassis.waitUntilDone();
		}

		turnToPoint(-24, -50, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-24, -50, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	}
}

void soloAutonWinPointNew() {
	// setup auton
	setPosition(-52.25, 16.5, 180);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	toggle_intake(true); // on
	turnToPoint(-50.5, 4, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-50.5, 4, {.maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(8);
	toggle_intake_riser();
	chassis.waitUntilDone();
	toggle_intake(true); // off
	
	turnToHeading(90, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(400);
	toggle_intake(true); // on
	leftMotorGroup.move(-20);
	rightMotorGroup.move(-20);
	pros::delay(600);
	toggle_clamp();

	turnToPoint(-54, 43, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-54, 43, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off

	// clamp onto mobile goal 1
	moveToPoint(-36, 18, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-24, 24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true); // on
	
	// turn towards and intake ring 1
	turnToPoint(-25, 44, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-25, 44, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// turn towards and intake ring #
	turnToPoint(-8, chassis.getPose().y, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-8, chassis.getPose().y, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(200);

	moveToPoint(-56, -24, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(200);
	toggle_intake(true); // off
	toggle_clamp();
	chassis.waitUntilDone();

	moveToPoint(-36, -18, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-24, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true); // on
}

void soloAutonWinPoint() {
	// setup auton
	setPosition(-60, 24, 0);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// curve into partner robot and intake their preload
	moveToPoint(-57, 43, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true, 1000);
	pros::delay(100);
	toggle_intake(true);
	pros::delay(400);
	toggle_intake(true);
	chassis.waitUntilDone();

	// clamp onto mobile goal 1
	moveToPose(-24, 24, 285, {.forwards = false, .lead = 0.3, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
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
	pros::delay(300);
	
	// point towards mobile goal 2
	turnToPoint(-24, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(400);
	toggle_intake(true);
	chassis.waitUntilDone();

	// clamp onto mobile goal 2 & score ring
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(27);
	toggle_clamp();
	chassis.waitUntilDone();

	// pick up ring 9
	turnToPoint(-24, -45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-24, -45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(500);
	
	// turn towards ladder
	turnToPoint(-15, -12, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	toggle_intake(true);

	if (matchType == 0) {
		// contact ladder
		moveToPoint(-16, -16, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1});
		turnToHeading(45, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	}
}

void skills() {
	// setup auton
	setPosition(-58, 0, 90);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// score preload on red alliance stake
	toggle_clamp();
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(400);
	toggle_intake(true); // on
	leftMotorGroup.move(-20);
	rightMotorGroup.move(-20);
	pros::delay(400);
	toggle_clamp();

	// move towards mobile goal 4
	moveToPoint(-53.5, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off
	turnToPoint(-49.5, -22, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// clamp onto mobile goal 4
	moveToPoint(-49.5, -22, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(17);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true); // on

	// intake and score rings 14, 19
	turnToPoint(-27, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-27, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(21, -45, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(21, -45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off

	// intake ring 23
	turnToPoint(2.5, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // on
	moveToPoint(2.5, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	auto_arm_state = 1;
	turnToHeading(180, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(700);
	toggle_intake(true); // off
	
	// score ring 23 on neutral stake
	leftMotorGroup.move(80);
	rightMotorGroup.move(80);
	toggle_intake(false);
	pros::delay(60);
	toggle_intake(false);
	auto_arm_state = 2;
	pros::delay(800);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
	pros::delay(100);
	moveToPoint(0, -50, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(200);
	auto_arm_state = 0;
	chassis.waitUntilDone();
	toggle_intake(true); // on

	// without neutral stake code
	// // score ring 23
	// turnToPoint(0, -57, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// intakeRiserState = true;
	// // toggle_intake(true); // on
	// moveToPoint(0, -57, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// turnToPoint(0, -48, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(0, -48, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// score rings 18, 17, 16, 22
	turnToPoint(-24, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-45, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// pros::delay(400);
	moveToPoint(-58, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-50, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-50, -58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	
	// place goal in corner
	turnToHeading(85, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);
	leftMotorGroup.move(-60);
	rightMotorGroup.move(-60);
	toggle_clamp();
	pros::delay(300);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);

	// clamp onto mobile goal 3
	turnToPoint(-50, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-50, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-48, 6, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 6, {.forwards = false, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1});
	moveToPoint(-48, 22, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(10);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake rings 11, 13
	turnToPoint(-24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(0, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(0, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});\
	toggle_intake(true); // off
	moveToPoint(-22, 22, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// intake rings 7, 5, 6, 2
	toggle_intake(true); // on
	turnToPoint(-24, 44, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 44, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-45, 47, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-45, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// pros::delay(400);
	moveToPoint(-58, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-50, 58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-50, 58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// place goal in corner
	turnToHeading(115, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(500);
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-80);
	rightMotorGroup.move(-80);
	pros::delay(700);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
	leftMotorGroup.move(80);
	rightMotorGroup.move(80);
	pros::delay(200);

	// intake ring 3
	turnToPoint(-5, 58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-5, 58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	auto_arm_state = 1;
	turnToHeading(0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(700);
	toggle_intake(true); // off
	
	// score ring 3 on neutral stake
	leftMotorGroup.move(80);
	rightMotorGroup.move(80);
	toggle_intake(false);
	pros::delay(60);
	toggle_intake(false);
	auto_arm_state = 2;
	pros::delay(800);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
	pros::delay(100);
	moveToPoint(0, 48, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(200);
	auto_arm_state = 0;
	chassis.waitUntilDone();
	toggle_intake(true); // on

	// intake ring 12
	turnToPoint(24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	intakeRiserState = false;
	moveToPoint(24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off

	// clamp onto mobile goal 3
	turnToPoint(30, 12, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(30, 12, {.forwards = false, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1});
	moveToPoint(48, 0, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(18);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true); // on

	// score rings 9, 10, 8
	turnToPoint(40, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(40, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(46, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(46, 46, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(56, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(56, 46, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, 48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// score rings 15, 20, 24
	turnToPoint(42, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(42, 0, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(44, -44, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(44, -44, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(34, -48, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(48, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_doinker();
	moveToPoint(48, -58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off

	// place goal in corner
	leftMotorGroup.move(50);
	rightMotorGroup.move(50);
	pros::delay(600);
	turnToHeading(0, {.maxSpeed = 127, .minSpeed = 80, .earlyExitRange = 5});
	turnToHeading(315, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_doinker();
	toggle_clamp();
	pros::delay(200);
	leftMotorGroup.move(-80);
	rightMotorGroup.move(-80);
	pros::delay(600);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);

	// score ring on blue alliance stake
	moveToPose(40, -1, 0, {.lead = 0.4, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(56, -1, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(56, -1, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	leftMotorGroup.move(-50);
	rightMotorGroup.move(-50);
	pros::delay(500);
	toggle_intake(true); // on
	leftMotorGroup.move(-20);
	rightMotorGroup.move(-20);
	pros::delay(800);
	toggle_clamp();

	// clamp onto mobile goal 2
	moveToPoint(60, 0.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false, 500);
	toggle_intake(true); // off
	turnToPoint(60, 28, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(60, 28, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(22);
	toggle_clamp();
	chassis.waitUntilDone();

	// place goal in corner
	turnToHeading(30, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_doinker();
	moveToPoint(64, 57, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false, 1000);
	turnToHeading(270, {.maxSpeed = 127, .minSpeed = 127, .earlyExitRange = 5});
	turnToHeading(225, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	pros::delay(100);
	leftMotorGroup.move(-100);
	rightMotorGroup.move(-100);
	pros::delay(600);
	leftMotorGroup.move(50);
	rightMotorGroup.move(50);
	pros::delay(200);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
}

void autonTest() { }