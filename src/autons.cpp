#include "main.h"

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
		moveToPose(0, -48, 90, 5000);
		moveToPose(36, -24, 45, 5000);
		moveToPose(48, 0, 0, 5000);
		moveToPose(36, 24, 315, 5000);
		moveToPose(0, 48, 285, 5000);
		moveToPose(-36, 24, 235, 5000);
		moveToPose(-48, 0, 195, 5000);
		moveToPose(-36, -24, 135, 5000);
		// moveTo(25.79, -32.702, 5000);
		// moveTo(47.08, 0.752, 5000);
		// moveTo(31.32, 40.842, 5000);
		// moveTo(-22.594, 40.566, 5000);
		// moveTo(-42.501, 18.447, 5000);
		// moveTo(-47.201, -12.796, 5000);
		// moveTo(-26.465, -45.144, 5000);
	}
}

void autonR1() {
	inertial.set_heading(270);
	chassis.setPose(-50, 24, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	chassis.moveToPoint(-24, 24, 100000, {.forwards = false, .maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1.5}, true);
	chassis.waitUntil(16);
	toggle_clamp();
	chassis.waitUntilDone();

	chassis.turnToPoint(-24, 48, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	chassis.moveToPoint(-24, 48, 100000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-24, 45, 500, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);

	pros::delay(300);
	chassis.turnToPoint(-12, 45, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-12, 45, 100000, {.maxSpeed = 30, .minSpeed = 10, .earlyExitRange = 1}, false);
	pros::delay(300);

	chassis.moveToPoint(-24, 45, 100000, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-10, 51, 100000, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, false);
	pros::delay(300);

	chassis.moveToPoint(-44, 28, 100000, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.turnToPoint(-48, 0, 100000, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake_riser();
	toggle_clamp();

	chassis.moveToPoint(-48, 2, 100000, {.maxSpeed = 40, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake_riser();
	intakeRiserState = true;
	chassis.turnToPoint(-72, 0, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	intakeRiserState = false;
	toggle_intake(true);

	toggle_clamp();
	chassis.moveToPose(-61, 0, 90, 100000, {.forwards = false, .lead = 0.2, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	leftMotorGroup.move(-20);
	rightMotorGroup.move(-20);
	pros::delay(1200);

	toggle_intake(true);
	chassis.moveToPose(-11, 13, 135, 100000, {.lead = 0.2, .maxSpeed = 127, .minSpeed = 20, .earlyExitRange = 1}, false);
	leftMotorGroup.move(20);
	rightMotorGroup.move(20);
	pros::delay(600);
	leftMotorGroup.move(0);
	rightMotorGroup.move(0);
}

void autonR2() {
	inertial.set_heading(270);
	chassis.setPose(-50, -60, 270);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	chassis.moveToPoint(-20, -60, 100000, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.turnToPoint(-14, -48, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-14, -48, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.turnToPoint(-6, -48, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-6, -48, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(6);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	chassis.moveToPoint(-22, -48, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_clamp();
	pros::delay(200);

	chassis.turnToPoint(-24, -22, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	chassis.moveToPoint(-24, -22, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(20);
	toggle_clamp();
	chassis.waitUntilDone();
	toggle_intake(true);

	pros::delay(1000);
}

void soloAutonWinPointR() {
	inertial.set_heading(30);
	chassis.setPose(-60, 36, 30);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	chassis.moveToPoint(-53, 46, 100000, {.forwards = true, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPose(-24, 24, 270, 100000, {.forwards = false, .lead = 0.3, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(32);
	toggle_clamp();
	toggle_intake(true);
	chassis.waitUntilDone();

	chassis.turnToPoint(-24, 48, 100000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-24, 48, 100000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);

	chassis.turnToPoint(-48, 0, 100000, {.forwards = true, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-48, 0, 100000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(48);
	toggle_clamp();
	chassis.waitUntilDone();

	chassis.turnToPoint(-24, -24, 100000, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-24, -24, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	chassis.waitUntil(10);
	toggle_intake(true);
	chassis.waitUntil(32);
	toggle_clamp();
	chassis.waitUntilDone();

	chassis.turnToPoint(-24, -48, 100000, {.forwards = true, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	chassis.moveToPoint(-24, -48, 100000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);

	chassis.moveToPose(-12, -12, 225, 100000, {.forwards = false, .lead = 0.4, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	pros::delay(500);
	toggle_clamp();
}

void autonTest() {
	inertial.set_heading(180);
	chassis.setPose(-48, 24, 180);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

	toggle_intake(true);
	chassis.moveToPoint(-48, 3, 100000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.turnToPoint(-72, 3, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	toggle_clamp();
	leftMotorGroup.move(-40);
	rightMotorGroup.move(-40);
	pros::delay(500);
	toggle_intake(true);
	pros::delay(500);
}