#include "main.h"
#include "config.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "selector.h"

Stopwatch stopwatch { "general" };

double metersToInches(double m) {
	return m * 39.3701;
}

double inchesToMeters(double in) {
	return in / 39.3701;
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

bool auto_intake_on = true;
void auto_intake() {
	while (auto_intake_on) {
		if (intakeDirection == 1) {
			intake.move(127);
  		rightIntake.move(127);

			int iterator = 0;
			while (iterator++ < 10 && intakeDirection != 0) {
				pros::delay(20);
			}
			// printf("Intake: %lf, %lf, %s, %d\n", intake.get_actual_velocity(), rightIntake.get_actual_velocity(), "OK", iterator);

			iterator = 0;
			while (iterator++ < 2 && intake.get_actual_velocity() < 50 && rightIntake.get_actual_velocity() < 50 && intakeDirection != 0 && !intakeRiserState) {
				pros::delay(20);
				// printf("Intake: %lf, %lf, %s, %d\n", intake.get_actual_velocity(), rightIntake.get_actual_velocity(), "STUCK", iterator);
			}

			if (iterator == 3) {
				intake.move(-127);
				rightIntake.move(-127);

				iterator = 0;
				while (iterator++ < 20 && intakeDirection != 0) {
					// printf("Intake: %lf, %lf, %s, %d\n", intake.get_actual_velocity(), rightIntake.get_actual_velocity(), "REV", iterator);
					pros::delay(20);
				}
			}
		}

		if (intakeDirection == -1) {
			intake.move(-127);
  		rightIntake.move(-127);
		}

		if (intakeDirection == 0) {
			intake.move(0);
  		rightIntake.move(0);
		}

		pros::delay(20);
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	// lvgl_screen_init(); // initialize lvgl screen

	// printf("Program start.\n");

	chassis.calibrate(); // calibrate sensors

	inertial.set_data_rate(5);
	verticalEncoder.set_data_rate(5);
	horizontalEncoder.set_data_rate(5);

	// pros::Task screen_task([&]() {
	// 	char text[80];
	// 	while (true) {
	// 		lemlib::Pose odomPos = chassis.getPose();

	// 		sprintf(text, "(%.2lf, %.2lf, %.2lf)\nIntake: %.0lf, %.0lf | Left Drive: %.0lf, %.0lf, %.0lf | Right Drive: %.0lf, %.0lf, %.0lf", odomPos.x, odomPos.y, odomPos.theta, intake.get_temperature(), rightIntake.get_temperature(), leftMotorB.get_temperature(), leftMotorM.get_temperature(), leftMotorF.get_temperature(), rightMotorB.get_temperature(), rightMotorM.get_temperature(), rightMotorF.get_temperature());
	// 		lv_label_set_text(stats_label, text);

	// 		pros::delay(200);
	// 	}
	// });
	
	pros::Task intake_task(auto_intake);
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
	stopwatch.reset();
	// printf("Autonomous started.\n");

	// autonTest();

	printf("Temperatures: I%.0lf,%.0lf L%.0lf,%.0lf,%.0lf R%.0lf,%.0lf,%.0lf\n",
					intake.get_temperature(), rightIntake.get_temperature(),
					leftMotorB.get_temperature(), leftMotorM.get_temperature(), leftMotorF.get_temperature(),
					rightMotorB.get_temperature(), rightMotorM.get_temperature(), rightMotorF.get_temperature());
	printf("Battery Level: %.0lf%%\n", pros::battery::get_capacity());

	if (matchType != 2) {
		printf("Autonomous Type: %s %s %s\n", ((color == 0) ? "Red" : "Blue"),
																					((autonType == 0) ? "AWP" : ((autonType == 1) ? "Zone 1" : "Zone 2")),
																					((matchType == 0) ? "Quals" : "Elims"));
	} else {
		printf("Autonomous Type: Skills\n");
	}
	
	if (matchType == 2) {
		skills();
	}

	else if (autonType == 0) {
		soloAutonWinPoint();
	} else if (autonType == 1 && matchType == 0) {
		auton1();
	} else if (autonType == 1 && matchType == 1) {
		auton1Elims();
	} else if (autonType == 2) {
		auton2();
	}

	printf("Autonomous Duration: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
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
	autonomous();
	auto_intake_on = false;
	toggle_odom_lift();

	int speed = 127;
	while (true) {
		// if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
		// 	speed += 5;
		// 	if (speed > 125) speed = 127;
		// 	controller.print(2, 0, "%d   ", speed);
		// } else if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
		// 	speed -= 5;
		// 	if (speed < 0) speed = 0;
		// 	controller.print(2, 0, "%d   ", speed);
		// }
		
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			intake.move(speed);
			rightIntake.move(speed);
			intakeDirection = 1;
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			intake.move(-speed);
			rightIntake.move(-speed);
			intakeDirection = -1;
		} else {
			intake.move(0);
			rightIntake.move(0);
			intakeDirection = 0;
		}

		// if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
		// 	toggle_intake(true);
		// } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
		// 	toggle_intake(false);
		// }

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
