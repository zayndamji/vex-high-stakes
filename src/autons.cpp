#include "arm.h"
#include "config.h"
#include "drive.h"
#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "pros/motors.h"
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

void auton1Safe() {
	// setup auton -10 in X from -48 in, -7 in Y from 24 in
	setPosition(-58, 17, 180);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	arm.setState(LOADING);
	moveToPoint(-58, 9, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_intake(true);
	pros::delay(300);
	toggle_intake(false);
	pros::delay(40);
	toggle_intake(false);
	arm.setState(IDLE_UP);
	chassis.waitUntilDone();

	arm.setState(SCORING_ALLIANCE);
	turnToPoint(-72, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);

	// clamp onto mobile goal 2
	moveToPoint(-36, 18, {.forwards = false, .maxSpeed = 127, .minSpeed = 50, .earlyExitRange = 1.5});
	arm.setState(IDLE_UP);
	moveToPoint(-25, 25, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake ring 2
	turnToPoint(-11, 40, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-11, 40, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-9, 51, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-9, 51, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});

	// intake ring 1
	moveToPoint(-14, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	if (withAllianceStake) {
		// intake stack
		turnToPoint(-48, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		turnToPoint(-48, 4, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, 4, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, -10, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

		if (matchType == 0) {
			// touch ladder
			moveToPoint(-48, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			turnToPoint(-32, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			arm.setState(IDLE_DOWN);
			moveToPoint(-32, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			leftMotorGroup.move(40);
			rightMotorGroup.move(40);
			pros::delay(400);
			leftMotorGroup.move(0);
			rightMotorGroup.move(0);
		} else {
			// move back from alliance stake
			moveToPoint(-48, 12, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			pros::delay(1000);
			arm.setState(IDLE_DOWN);

			// drive to other side
			turnToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		}
	} else {
		if (matchType == 0) {
			pros::delay(600);

			// touch ladder
			turnToPoint(-24, 12, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			pros::delay(400);
			arm.setState(IDLE_DOWN);
			moveToPoint(-24, 12, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			turnToPoint(-24, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			leftMotorGroup.move(40);
			rightMotorGroup.move(40);
			pros::delay(400);
			leftMotorGroup.move(0);
			rightMotorGroup.move(0);
		} else {
			pros::delay(3500);
			turnToPoint(-56, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			arm.setState(IDLE_DOWN);
			moveToPoint(-56, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			toggle_intake(true);
			turnToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		}
	}
}

void auton1() {
	// setup auton 6 X, 1.75 Y
	setPosition(-54, 25, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// clamp onto mobile goal 2
	moveToPoint(-36, 25, {.forwards = false, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1.5});
	moveToPoint(-26, 25, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(6);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake ring 2, 3
	turnToPoint(-10, 39, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-10, 39, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-9, 52, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(200);
	moveToPoint(-9, 52, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	pros::delay(100);

	// intake ring 1
	moveToPoint(-14, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(600);

	if (withAllianceStake) {
		turnToPoint(-48, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		stop_intake_when_ring_detected = true;
		moveToPoint(-48, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		turnToPoint(-48, 6, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, 6, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
		pros::delay(800);
		moveToPoint(-48, -8, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(300);
		arm.setState(LOADING);
		stop_intake_when_ring_detected = false;
		chassis.waitUntilDone();
		moveToPoint(-48, -2, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

		turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		pros::delay(50);

		// printf("%d\n", front_distance.get_distance());
		double aimedX = chassis.getPose().x;
		if (color == 1) aimedX = -aimedX;
		aimedX -= (front_distance.get_distance()-330)/25.4;
		moveToPoint(aimedX, chassis.getPose().y, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		// printf("%d\n", front_distance.get_distance());

		intakeDirection = -1;
		pros::delay(40);
		intakeDirection = 0;
		arm.setState(IDLE_UP);
		
		while (front_distance.get_distance() > 290) {
			int diff = abs(front_distance.get_distance() - 290);

			if (diff > 50) {
				leftMotorGroup.move(40);
				rightMotorGroup.move(40);
			} else {
				leftMotorGroup.move(20);
				rightMotorGroup.move(20);
			}

			// printf("%d\n", front_distance.get_distance());

			pros::delay(10);
		}

		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
		// printf("%d\n", front_distance.get_distance());

		arm.setState(SCORING_ALLIANCE);
		// printf("%d\n", front_distance.get_distance());
		turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		// printf("%d\n", front_distance.get_distance());
		
		// wiggle
		for (int i = 0; i < 5; i++) {
			leftMotorGroup.move(20);
			rightMotorGroup.move(-20);
			pros::delay(100);
			leftMotorGroup.move(-20);
			rightMotorGroup.move(20);
			pros::delay(100);
		}

		if (matchType == 0) {
			// touch pole
			toggle_intake(true);
			moveToPoint(-50, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			arm.setState(IDLE_DOWN);
			turnToPoint(-36, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-36, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			leftMotorGroup.move(40);
			rightMotorGroup.move(40);
			pros::delay(400);
			leftMotorGroup.move(0);
			rightMotorGroup.move(0);
		} else {
			// go to other side
			toggle_intake(true);
			arm.setState(IDLE_DOWN);
			// moveToPoint(-50, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
			pros::delay(400);
			turnToPoint(-62, -36, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			toggle_doinker();
			moveToPoint(-62, -36, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			// turnToPoint(-62, -60, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		}
	} else {
		if (matchType == 0) {
			pros::delay(200);

			// touch pole
			turnToPoint(-24, 12, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-24, 12, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			leftMotorGroup.move(40);
			rightMotorGroup.move(40);
			pros::delay(400);
			leftMotorGroup.move(0);
			rightMotorGroup.move(0);
		} else {
			pros::delay(5500);
			turnToPoint(-56, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-56, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			toggle_intake(true);
			turnToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-60, -56, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		}
	}
}

void auton2Safe() {
	// setup auton -10 in X from -48 in, +7 in Y from -24 in
	setPosition(-58, -17, 0);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	arm.setState(LOADING);
	moveToPoint(-58, -9, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_intake(true);
	pros::delay(300);
	toggle_intake(false);
	pros::delay(40);
	toggle_intake(false);
	arm.setState(IDLE_UP);
	chassis.waitUntilDone();

	arm.setState(SCORING_ALLIANCE);
	turnToPoint(-72, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);

	// clamp onto mobile goal 2
	moveToPoint(-36, -18, {.forwards = false, .maxSpeed = 127, .minSpeed = 50, .earlyExitRange = 1.5});
	arm.setState(IDLE_UP);
	moveToPoint(-25, -25, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();
	
	// turn and intake ring 9
	turnToPoint(-24, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // on
	moveToPoint(-24, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);

	// drop goal M2
	turnToHeading(90, {.maxSpeed = 127, .minSpeed = 80, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_clamp();
	chassis.waitUntilDone();
	turnToHeading(0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(100);

	// clamp onto goal M3 and score ring 9
	turnToHeading(270, {.maxSpeed = 80, .minSpeed = 5, .earlyExitRange = 1});
	moveToPoint(-7.5, chassis.getPose().y, {.forwards = false, .maxSpeed = 40, .minSpeed = 5, .earlyExitRange = 1}, true);
	chassis.waitUntil(15);
	toggle_clamp();
	chassis.waitUntilDone();
	pros::delay(400);

	moveToPoint(-13, chassis.getPose().y, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(100);

	if (withAllianceStake) {
		turnToPoint(-48, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		turnToPoint(-48, -4, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, -4, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
		pros::delay(600);
		moveToPoint(-48, 8, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

		if (matchType == 0) {
			// touch pole
			toggle_intake(true);
			turnToPoint(-24, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 4});
			arm.setState(IDLE_DOWN);
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-24, 0, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 4});
		} else {
			// move towards center line
			toggle_intake(true);
			moveToPoint(-16, -36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
			pros::delay(500);
			arm.setState(IDLE_DOWN);
			chassis.waitUntilDone();
		}
	} else {
		if (matchType == 0) {
			// touch pole
			pros::delay(500);
			moveToPoint(-24, -18, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 4}, true);
			pros::delay(500);
			arm.setState(IDLE_DOWN);
			chassis.waitUntilDone();

			toggle_intake(true);
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-24, 0, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 2}, false, 1000);
		} else { 
			// intake ring
			pros::delay(2000);
			toggle_intake(true);
		}
	}
}

void auton2() {
	// setup auton -5 X, -13 Y
	setPosition(-53, -61, 90);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	arm.setState(LOADING);
	moveToPoint(-40, -61, {.maxSpeed = 127, .minSpeed = 127, .earlyExitRange = 1}, true);
	pros::delay(200);
	toggle_intake(true);
	chassis.waitUntilDone();

	if (color == 0) {
		moveToPoint(-16.5, -56.5, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(300);
		toggle_intake(false);
		pros::delay(40);
		toggle_intake(false);
		arm.setState(IDLE_UP);
		chassis.waitUntilDone();

		turnToHeading(22, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(150);
		toggle_doinker();
		chassis.waitUntilDone();

		turnToHeading(335, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		toggle_doinker();
		turnToHeading(355, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	} else {
		moveToPoint(-15.5, -55.5, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(300);
		toggle_intake(false);
		pros::delay(40);
		toggle_intake(false);
		arm.setState(IDLE_UP);
		chassis.waitUntilDone();
		
		turnToHeading(75, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
		pros::delay(200);
		toggle_doinker();
		pros::delay(300);
		chassis.waitUntilDone();

		turnToHeading(20, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		toggle_doinker();
		turnToHeading(35, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	}

	toggle_intake(true);
	turnToPoint(-24, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);

	turnToPoint(-10, -40, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-10, -40, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(11);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	moveToPoint(-24, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-40, -34, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 2});
	toggle_clamp();
	toggle_intake(true);
	moveToPoint(-40, -34, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 2});

	turnToPoint(-24, -24, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(10);
	toggle_clamp();
	chassis.waitUntilDone();

	if (withAllianceStake) {
		toggle_intake(true);
		if (color == 0) {
			turnToPoint(-45, -20, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-45, -20, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		} else {
			turnToPoint(-46, -20, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
			moveToPoint(-46, -20, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		}
		turnToPoint(-48, -5.5, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		moveToPoint(-48, -5.5, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
		pros::delay(400);
		moveToPoint(-48, 6, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
		if (color == 0) {
			moveToPoint(-48, 1.5, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		} else {
			moveToPoint(-48, 2.5, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
		}

		turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		pros::delay(50);

		// printf("%d\n", front_distance.get_distance());
		double aimedX = chassis.getPose().x;
		if (color == 1) aimedX = -aimedX;
		aimedX -= (front_distance.get_distance()-340)/25.4;
		moveToPoint(aimedX, chassis.getPose().y, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		// printf("%d\n", front_distance.get_distance());

		intakeDirection = -1;
		pros::delay(40);
		intakeDirection = 0;
		arm.setState(IDLE_UP);
		
		while (front_distance.get_distance() > 290) {
			int diff = abs(front_distance.get_distance() - 290);

			if (diff > 50) {
				leftMotorGroup.move(50);
				rightMotorGroup.move(50);
			} else {
				leftMotorGroup.move(20);
				rightMotorGroup.move(20);
			}

			// printf("%d\n", front_distance.get_distance());

			pros::delay(10);
		}

		leftMotorGroup.move(0);
		rightMotorGroup.move(0);
		// printf("%d\n", front_distance.get_distance());

		arm.setState(SCORING_ALLIANCE);
		// printf("%d\n", front_distance.get_distance());
		turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
		// printf("%d\n", front_distance.get_distance());
		
		// wiggle
		for (int i = 0; i < 2; i++) {
			leftMotorGroup.move(20);
			rightMotorGroup.move(-20);
			pros::delay(100);
			leftMotorGroup.move(-20);
			rightMotorGroup.move(20);
			pros::delay(100);
		}

		if (matchType == 0) {
			// touch pole
			moveToPoint(-24, -18, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 4}, true);
			pros::delay(300);
			arm.setState(IDLE_DOWN);
			chassis.waitUntilDone();
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-22, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 2}, false, 1000);
		} else {
			// move towards center line
			toggle_intake(true);
			moveToPoint(-16, -36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
			pros::delay(500);
			arm.setState(IDLE_DOWN);
			chassis.waitUntilDone();
		}
	} else {
		if (matchType == 0) {
			// touch pole
			moveToPoint(-24, -18, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 4}, true);
			pros::delay(500);
			arm.setState(IDLE_DOWN);
			chassis.waitUntilDone();
			chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
			moveToPoint(-24, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 2}, false, 1000);
		} else {
			// move towards center line
			toggle_intake(true);
			moveToPoint(-16, -36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
			pros::delay(500);
			arm.setState(IDLE_DOWN);
			chassis.waitUntilDone();
		}
	}

	return;

	turnToHeading(0, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	
	moveToPoint(-28, -62, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	toggle_intake(true);
	turnToPoint(-24, -43, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -43, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);

	turnToPoint(-24, -27, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -27, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(15);
	toggle_clamp();
	chassis.waitUntilDone();

	turnToPoint(-48, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-48, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	stop_intake_when_ring_detected = true;
	turnToPoint(-48, -4, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, -4, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(600);
	arm.setState(LOADING);
	stop_intake_when_ring_detected = false;
	moveToPoint(-48, 8, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 1.5, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	turnToPoint(-55, 1.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-55, 1.5, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false, 1000);

	intakeDirection = -1;
	pros::delay(40);
	intakeDirection = 0;
	arm.setState(SCORING_ALLIANCE);
	turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});

	// wiggle
	for (int i = 0; i < 4; i++) {
		leftMotorGroup.move(20);
		rightMotorGroup.move(-20);
		pros::delay(100);
		leftMotorGroup.move(-20);
		rightMotorGroup.move(20);
		pros::delay(100);
	}

	// touch pole
	toggle_intake(true);
	moveToPoint(-50, -0.5, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	arm.setState(IDLE_DOWN);
	turnToPoint(-36, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-36, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	leftMotorGroup.move(40);
	rightMotorGroup.move(40);
	pros::delay(400);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
}

void soloAutonWinPoint() {
	// setup auton -10 in X from -48 in, +7 in Y from -24 in
	setPosition(-58, 17, 180);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	arm.setState(LOADING);
	moveToPoint(-58, 9, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_intake(true);
	pros::delay(300);
	toggle_intake(false);
	pros::delay(40);
	toggle_intake(false);
	arm.setState(IDLE_UP);
	chassis.waitUntilDone();

	arm.setState(SCORING_ALLIANCE);
	turnToPoint(-72, 0, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);

	// clamp onto mobile goal 2
	moveToPoint(-36, 18, {.forwards = false, .maxSpeed = 127, .minSpeed = 50, .earlyExitRange = 1.5});
	arm.setState(IDLE_UP);
	moveToPoint(-24, 24, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake ring 2
	turnToPoint(-11, 40, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true);
	moveToPoint(-11, 40, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-9, 51, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-9, 51, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});

	// intake ring 1
	moveToPoint(-14, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1.5});
	turnToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// intake stack and drop goal
	turnToPoint(-48, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_clamp();
	turnToPoint(-48, 4, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 4, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, -10, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// clamp onto goal
	turnToPoint(-34, -18, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
	pros::delay(100);
	toggle_intake(true);
	chassis.waitUntilDone();
	moveToPoint(-34, -18, {.forwards = false, .maxSpeed = 127, .minSpeed = 50, .earlyExitRange = 1});
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(8);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	// intake ring
	turnToPoint(-24, -46, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -46, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// touch ladder
	moveToPoint(-24, -24, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 4});
	arm.setState(IDLE_DOWN);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	turnToPoint(0, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 2});
	toggle_intake(true);
	moveToPoint(0, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 2}, false, 1000);

	return;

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
	// toggle_intake_riser();
	moveToPoint(-50, 0, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	// toggle_intake_riser();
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
	setPosition(-57, 0, 90);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	// score preload on red alliance stake
	moveToPoint(-63, 0, {.forwards = false, .maxSpeed = 40, .minSpeed = 5, .earlyExitRange = 1});
	toggle_intake(true); // on
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
	pros::delay(400);

	// move towards mobile goal 4
	moveToPoint(-48, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off
	turnToPoint(-48, -22, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// clamp onto mobile goal 4
	moveToPoint(-48, -22, {.forwards = false, .maxSpeed = 50, .minSpeed = 5, .earlyExitRange = 1}, true);
	chassis.waitUntil(17);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true); // on

	// intake and score rings 14, 19
	turnToPoint(-27, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-27, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// turnToPoint(0, -40, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(0, -40, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// turnToPoint(21, -45, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(21, -45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// toggle_intake(true); // off

	// intake ring 23
	// turnToPoint(1, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// toggle_intake(true); // on
	// moveToPoint(1, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// auto_arm_state = 1;
	// turnToHeading(180, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// pros::delay(700);
	// toggle_intake(true); // off
	
	// score ring 23 on neutral stake
	// leftMotorGroup.move(80);
	// rightMotorGroup.move(80);
	// toggle_intake(false);
	// pros::delay(60);
	// toggle_intake(false);
	// auto_arm_state = 2;
	// pros::delay(800);
	// leftMotorGroup.move(0);
	// rightMotorGroup.move(0);
	// pros::delay(100);
	// moveToPoint(0, -50, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	// pros::delay(200);
	// auto_arm_state = 0;
	// chassis.waitUntilDone();
	// toggle_intake(true); // on

	// without neutral stake code
	// score ring 23
	turnToPoint(0, -57, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// toggle_intake(true); // on
	moveToPoint(0, -57, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(0, -47, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(0, -47, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});

	// score rings 18, 17, 16, 22
	turnToPoint(-24, -47, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, -47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-45, -47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);
	moveToPoint(-58, -47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-46, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-46, -58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	
	// place goal in corner
	turnToHeading(70, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(800);
	leftMotorGroup.move(-90);
	rightMotorGroup.move(-90);
	toggle_clamp();
	pros::delay(300);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);

	// clamp onto mobile goal 3
	turnToPoint(-48, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-48, 6, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-48, 6, {.forwards = false, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1});
	moveToPoint(-48, 25, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(14);
	toggle_clamp();
	chassis.waitUntilDone();

	// intake rings 11, 13
	turnToPoint(-24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-24, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(600);
	toggle_intake(true); // off
	turnToPoint(-3, 3, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-3, 3, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // on
	moveToPoint(2, -2, {.maxSpeed = 40, .minSpeed = 5, .earlyExitRange = 1});
	pros::delay(600);
	toggle_intake(true); // off
	moveToPoint(-22, 22, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// intake rings 7, 5, 6, 2
	toggle_intake(true); // on
	turnToPoint(-23, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-23, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(-44, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-44, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(400);
	moveToPoint(-58, 47, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(300);
	turnToPoint(-46, 58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(-46, 58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// place goal in corner
	turnToHeading(115, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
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

	// // intake ring 3
	// turnToPoint(-1, 56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(-1, 56, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// // auto_arm_state = 1;
	// turnToHeading(0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// pros::delay(700);
	// toggle_intake(true); // off
	
	// // score ring 3 on neutral stake
	// leftMotorGroup.move(80);
	// rightMotorGroup.move(80);
	// toggle_intake(false);
	// pros::delay(60);
	// toggle_intake(false);
	// // auto_arm_state = 2;
	// pros::delay(800);
	// leftMotorGroup.move(0);
	// rightMotorGroup.move(0);
	// pros::delay(100);
	// moveToPoint(0, 48, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	// pros::delay(200);
	// // auto_arm_state = 0;
	// chassis.waitUntilDone();
	// toggle_intake(true); // on

	// move to other side
	turnToPoint(0, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(0, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// intake ring 12
	turnToPoint(24, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// intakeRiserState = false;
	moveToPoint(24, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	pros::delay(200);
	toggle_intake(true); // off

	// clamp onto mobile goal 3
	turnToPoint(40, 8, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(40, 8, {.forwards = false, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1});
	moveToPoint(49, -1, {.forwards = false, .maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(9);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true); // on

	// score rings 9, 10, 8
	turnToPoint(44, 24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(44, 24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(48, 48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(60, 46, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(60, 46, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(48, 36, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, 48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, 48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

	// score rings 15, 20
	turnToPoint(46, 0, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(46, 0, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, -24, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, -24, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(24, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(24, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToPoint(34, -48, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(34, -48, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off
	turnToPoint(48, -58, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_doinker();
	moveToPoint(48, -58, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});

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
	// moveToPose(40, 1, 0, {.lead = 0.4, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	// turnToPoint(56, 1, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(56, 1, {.forwards = false, .maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	// turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	// moveToPoint(65.5, 1, {.forwards = false, .maxSpeed = 40, .minSpeed = 5, .earlyExitRange = 1});
	toggle_intake(true); // on
	// leftMotorGroup.move(0);
	// rightMotorGroup.move(0);
	// pros::delay(400);

	// clamp onto mobile goal 2
	moveToPoint(46, 0, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	toggle_intake(true); // off
	turnToPoint(60, 28, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1});
	moveToPoint(60, 28, {.forwards = false, .maxSpeed = 50, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(28);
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

	// turn on climb
	intakeDirection = -1;
	pros::delay(40);
	intakeDirection = 0;
	arm.setState(SCORING_NEUTRAL);

	// climb
	moveToPoint(28, 28, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1});
	turnToHeading(45, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 5});
	toggle_odom_lift(true);
	leftMotorGroup.move(-60);
	rightMotorGroup.move(-60);
	pros::delay(1000);
	leftMotorGroup.move(10);
	rightMotorGroup.move(10);
	pros::delay(200);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
}

void autonTest() {
	setPosition(-48, 0, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	arm.setState(LOADING);
	pros::delay(100);
	intakeDirection = 1;
	pros::delay(400);
	intakeDirection = -1;
	pros::delay(40);
	intakeDirection = 0;
	arm.setState(IDLE_UP);

	printf("%d\n", front_distance.get_distance());
	double aimedX = chassis.getPose().x;
	if (color == 0) aimedX -= (front_distance.get_distance()-290)/25.4;
	else aimedX += (front_distance.get_distance()-290)/25.4;
	moveToPoint(aimedX, chassis.getPose().y, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1});
	printf("%d\n", front_distance.get_distance());
	
	while (front_distance.get_distance() > 260) {
		int diff = abs(front_distance.get_distance() - 260);

		if (diff > 50) {
			leftMotorGroup.move(40);
			rightMotorGroup.move(40);
		} else {
			leftMotorGroup.move(20);
			rightMotorGroup.move(20);
		}

		printf("%d\n", front_distance.get_distance());

		pros::delay(10);
	}

	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
	printf("%d\n", front_distance.get_distance());

	arm.setState(SCORING_ALLIANCE);
	printf("%d\n", front_distance.get_distance());
	turnToHeading(270, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1});
	printf("%d\n", front_distance.get_distance());
	
	// wiggle
	for (int i = 0; i < 4; i++) {
		leftMotorGroup.move(20);
		rightMotorGroup.move(-20);
		pros::delay(100);
		leftMotorGroup.move(-20);
		rightMotorGroup.move(20);
		pros::delay(100);
	}
}