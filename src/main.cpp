#include "main.h"
#include "config.h"
#include "lemlib/api.hpp"

Stopwatch stopwatch { "general" };

double metersToInches(double m) {
	return m * 39.3701;
}

double inchesToMeters(double in) {
	return in / 39.37;
}

double average(double num1, double num2) {
	return (num1 + num2) / 2.0;
}

void resetUsingGPS() {
	// bool leftGPSValid = leftGPS.get_error() < 0.011;
	// bool rightGPSValid = rightGPS.get_error() < 0.011;

	// if (leftGPSValid && !rightGPSValid) {
	// 	pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 	chassis.setPose(metersToInches(leftGPSData.x), metersToInches(leftGPSData.y), inertial.get_heading());
	// }

	// if (rightGPSValid && !leftGPSValid) {
	// 	pros::gps_position_s_t rightGPSData = rightGPS.get_position();
	// 	chassis.setPose(metersToInches(rightGPSData.x), metersToInches(rightGPSData.y), inertial.get_heading());
	// }

	// if (leftGPSValid && rightGPSValid) {
	// 	pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 	pros::gps_position_s_t rightGPSData = rightGPS.get_position();
	// 	chassis.setPose(metersToInches(average(leftGPSData.x, rightGPSData.x)), metersToInches(average(leftGPSData.y, rightGPSData.y)), inertial.get_heading());
	// }
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	lvgl_screen_init(); // initialize lvgl screen
	// pros::lcd::initialize(); // initialize brain screen
	chassis.calibrate(); // calibrate sensors

	inertial.set_data_rate(5);
	verticalEncoder.set_data_rate(5);
	horizontalEncoder.set_data_rate(5);

	pros::Task screen_task([&]() {
		char text[80];
		while (true) {
			lemlib::Pose odomPos = chassis.getPose();

			sprintf(text, "(%.2lf, %.2lf, %.2lf)\nIntake: %.0lf | Left Drive: %.0lf, %.0lf, %.0lf | Right Drive: %.0lf, %.0lf, %.0lf", odomPos.x, odomPos.y, odomPos.theta, intake.get_temperature(), leftMotorB.get_temperature(), leftMotorM.get_temperature(), leftMotorF.get_temperature(), rightMotorB.get_temperature(), rightMotorM.get_temperature(), rightMotorF.get_temperature());
			lv_label_set_text(stats_label, text);

			pros::delay(200);
		}
	});

	// print position to brain screen
	// pros::Task screen_task([&]() {
	// 	while (true) {
	// 		lemlib::Pose odomPos = chassis.getPose();
	// 		// pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 		// pros::gps_position_s_t rightGPSData = rightGPS.get_position();

	// 		// print robot location to the brain screen
	// 		pros::lcd::print(0, "Odom: (%.3f, %.3f, %.3f deg)  ", odomPos.x, odomPos.y, odomPos.theta);
	// 		pros::lcd::print(1, "Encoders: %.2lf, %.2lf  ", verticalEncoder.get_position()/100.0, horizontalEncoder.get_position()/100.0);
	// 		pros::lcd::print(2, "Left Drive: %.0lf, %.0lf, %.0lf   ", leftMotorB.get_temperature(), leftMotorM.get_temperature(), leftMotorF.get_temperature());
	// 		pros::lcd::print(3, "Right Drive: %.0lf, %.0lf, %.0lf  ", rightMotorB.get_temperature(), rightMotorM.get_temperature(), rightMotorF.get_temperature());
	// 		pros::lcd::print(4, "Intake: %.0lf  ", intake.get_temperature());
	// 		// pros::lcd::print(5, "GPSL: (%.3f, %.3f, %.3f deg)  ", metersToInches(leftGPSData.x), metersToInches(leftGPSData.y), leftGPS.get_heading());
	// 		// pros::lcd::print(6, "GPSR: (%.3f, %.3f, %.3f deg)  ", metersToInches(rightGPSData.x), metersToInches(rightGPSData.y), rightGPS.get_heading());
	// 		// pros::lcd::print(7, "Accuracy: %.3f, %.3f  ", leftGPS.get_error(), rightGPS.get_error());
	// 		pros::lcd::print(8, "Program Time: %.3f sec  ", (stopwatch.get() / 1000.0)); // time

	// 		// delay to save resources
	// 		pros::delay(20);
	// 	}
	// });

	// pros::Task gps_task([&]() {
	// 	while (inertial.is_calibrating()) {
	// 		pros::delay(100);
	// 	}

	// 	while (true) {
	// 		bool leftGPSValid = leftGPS.get_error() < 0.011;
	// 		bool rightGPSValid = rightGPS.get_error() < 0.011;

	// 		if (leftGPSValid && !rightGPSValid) {
	// 			pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 			chassis.setPose(metersToInches(leftGPSData.x), metersToInches(leftGPSData.y), inertial.get_heading());
	// 		}

	// 		if (rightGPSValid && !leftGPSValid) {
	// 			pros::gps_position_s_t rightGPSData = rightGPS.get_position();
	// 			chassis.setPose(metersToInches(rightGPSData.x), metersToInches(rightGPSData.y), inertial.get_heading());
	// 		}

	// 		if (leftGPSValid && rightGPSValid) {
	// 			pros::gps_position_s_t leftGPSData = leftGPS.get_position();
	// 			pros::gps_position_s_t rightGPSData = rightGPS.get_position();
	// 			chassis.setPose(metersToInches(average(leftGPSData.x, rightGPSData.x)), metersToInches(average(leftGPSData.y, rightGPSData.y)), inertial.get_heading());
	// 		}

	// 		pros::delay(50);
	// 	}
	// });
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

void moveTo(double x, double y, int timeout) {
	chassis.moveToPoint(x, y, 100000, {.maxSpeed = 70, .minSpeed = 70, .earlyExitRange = 1.5}, false);
	resetUsingGPS();
}

void moveToPose(double x, double y, double theta, int timeout) {
	chassis.moveToPose(x, y, theta, 100000, {.lead = 0.15, .maxSpeed = 127, .minSpeed = 70, .earlyExitRange = 1}, false);
	resetUsingGPS();
}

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

	chassis.turnToPoint(-10, 40, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	chassis.moveToPoint(-10, 40, 100000, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1}, false);
	pros::delay(300);
	chassis.moveToPoint(-12, 37, 100000, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-10, 53, 100000, {.maxSpeed = 60, .minSpeed = 10, .earlyExitRange = 1}, false);
	pros::delay(300);

	chassis.turnToPoint(-24, 48, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-24, 48, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);

	chassis.moveToPoint(-18, 50, 100000, {.forwards = false, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-48, 12, 100000, {.maxSpeed = 80, .minSpeed = 80, .earlyExitRange = 1}, false);
	toggle_intake_riser();
	chassis.moveToPoint(-48, 0, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	pros::delay(300);
	chassis.moveToPoint(-48, 12, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	toggle_clamp();

	chassis.turnToPoint(-60, 0, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	chassis.moveToPoint(-60, -6, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	
	chassis.turnToPoint(-72, 0, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	toggle_intake(true);
	leftMotorGroup.move(-40);
	rightMotorGroup.move(-40);
	pros::delay(1000);

	chassis.moveToPose(-12, 12, 135, 100000, {.lead = 0.2, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);

	// chassis.turnToPoint(-24, 56, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// toggle_intake(true);
	// chassis.moveToPoint(-24, 56, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);

	// chassis.turnToPoint(-12, 53, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// chassis.moveToPoint(-12, 53, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// pros::delay(300);

	// chassis.moveToPoint(-24, 38, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// chassis.turnToPoint(-6, 43, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// chassis.moveToPoint(-6, 43, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// pros::delay(300);

	// chassis.moveToPose(-48, 24, 45, 100000, {.forwards = false, .lead = 0.2, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, true);
	// chassis.waitUntil(4);
	// toggle_intake(true);
	// chassis.waitUntilDone();
	// chassis.turnToPoint(-48, -6, 100000, {.maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// toggle_clamp();
	// chassis.moveToPose(-48, -6, 180, 100000, {.lead = 0.2, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);

	// chassis.turnToPoint(-64, 6, 100000, {.forwards = false, .maxSpeed = 80, .minSpeed = 10, .earlyExitRange = 1}, false);
	// leftMotorGroup.move(-127);
	// rightMotorGroup.move(-127);
	// pros::delay(500);
	// leftMotorGroup.move(-40);
	// rightMotorGroup.move(-40);
	// pros::delay(500);
	
	// chassis.moveToPose(-12, 12, 135, 100000, {.lead = 0.2, .maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 1}, false);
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

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	// autonTest();
	if (color == 0 && autonType == 1 && matchType == 0) {
		autonR1();
	} else if (color == 0 && autonType == 0 && matchType == 0) {
		soloAutonWinPointR();
	}
	
	// inertial.set_heading(180);
	// chassis.setPose(-60, 12, 180);
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

	// chassis.moveToPoint(-60, 0, 1000, {.maxSpeed = 70, .minSpeed = 10, .earlyExitRange = 1}, false);
	// chassis.turnToHeading(270, 1000, {.maxSpeed = 127, .minSpeed = 10, .earlyExitRange = 3}, false);
	// chassis.tank(70, 70, true);
	// pros::delay(500);

	// chassis.moveToPoint(-50, 0, 1000, {.forwards = false, .maxSpeed = 70, .minSpeed = 40, .earlyExitRange = 1}, false);
	// // pros::delay(1000);
	// chassis.moveToPoint(-30, 20, 1000, {.forwards = false, .maxSpeed = 70, .minSpeed = 40, .earlyExitRange = 1}, false);
	// // pros::delay(1000);
	// chassis.moveToPoint(-28, 54, 1000, {.forwards = false, .maxSpeed = 70, .minSpeed = 40, .earlyExitRange = 1}, false);
	// // pros::delay(1000);
	// chassis.moveToPoint(-16, 16, 1000, {.maxSpeed = 127, .minSpeed = 20, .earlyExitRange = 1}, false);

	// chassis.moveToPoint(-50, 0, 1000, {.forwards = false, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1}, false);
	// // pros::delay(1000);
	// chassis.moveToPose(-30, 20, 210, 1000, {.forwards = false, .lead = 0.35, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1}, false);
	// // pros::delay(1000);
	// chassis.moveToPose(-28, 54, 180, 1000, {.forwards = false, .lead = 0.35, .maxSpeed = 127, .minSpeed = 40, .earlyExitRange = 1}, false);
	// // pros::delay(1000);
	// chassis.moveToPose(-6, 6, 135, 1000, {.lead = 0.35, .maxSpeed = 127, .minSpeed = 20, .earlyExitRange = 1}, false);

	// printf("Milliseconds,Heading,Vertical,Horizontal\n");
	// int i = 0;
	// while (true) {
	// 	printf("%d,%lf,%d,%d\n", i, inertial.get_heading(), verticalEncoder.get_position(), horizontalEncoder.get_position());
	// 	pros::delay(5);
	// 	i+=5;
	// }
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
	while (true) {
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			intake.move(127);
			rightIntake.move(127);
			intakeDirection = 1;
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			intake.move(-127);
			rightIntake.move(-127);
			intakeDirection = -1;
		} else {
			intake.move(0);
			rightIntake.move(0);
			intakeDirection = 0;
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
			toggle_clamp();
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
			toggle_doinker();
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
			toggle_climb();
			toggle_odom_lift();
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
			toggle_intake_riser();
		}

		int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int leftX = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X);

		chassis.arcade(leftY, leftX);

		pros::delay(25);
	}
}
