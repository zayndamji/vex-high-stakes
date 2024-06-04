#include "main.h"

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	pros::lcd::print(0, "Inertial: ... deg   ");
	pros::lcd::print(1, "X: ... in, Y: ... in   ");
	pros::lcd::print(2, "Forward rotation sensor: %.2lf deg, %.2lf in   ", chassis.ForwardTracker.get_position(), chassis.get_ForwardTracker_position());
	pros::lcd::print(3, "Sideways rotation sensor: %.2lf deg, %.2lf in   ", chassis.SidewaysTracker.get_position(), chassis.get_SidewaysTracker_position());

	inertial.reset();
	while (inertial.is_calibrating()) {
		pros::delay(20);
	}
	printf("Inertial calibrated.\n");

	chassis.set_coordinates(0, 0, 0);
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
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
	setDefaultOdomConstants();
	chassis.drive_to_point(0, 72);
	pros::delay(400);
	chassis.stop(pros::MotorBrake::coast);
	while(true) {
		printf("%lf, %lf, %lf, %lf, %lf\n", chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading(), chassis.get_ForwardTracker_position(), chassis.get_SidewaysTracker_position());
		pros::delay(100);
	}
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
		chassis.control_arcade();
		printf("%lf, %lf, %lf, %lf, %lf\n", chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading(), chassis.get_ForwardTracker_position(), chassis.get_SidewaysTracker_position());
		pros::lcd::print(0, "Inertial: %.2lf deg   ", chassis.get_absolute_heading());
		pros::lcd::print(1, "X: %.2lf in, Y: %.2lf in   ", chassis.get_X_position(), chassis.get_Y_position());
		pros::lcd::print(2, "Forward rotation sensor: %.2lf deg, %.2lf in   ", chassis.ForwardTracker.get_position(), chassis.get_ForwardTracker_position());
		pros::lcd::print(3, "Sideways rotation sensor: %.2lf deg, %.2lf in   ", chassis.SidewaysTracker.get_position(), chassis.get_SidewaysTracker_position());
		pros::delay(20);
	}
}
