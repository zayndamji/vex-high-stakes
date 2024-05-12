#include "main.h"
#include "autons.h"
#include "config.h"
#include "pneumatic.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"

#define QUAL_AUTONS "CloseSafe", "Far" // Order: 1,2
#define ELIM_AUTONS "Close", "6Ball", "Rush" // Order -1, -2, -3

const char *qualAutons[] = {QUAL_AUTONS, ""};
const char *elimAutons[] = {ELIM_AUTONS, ""};

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	setDefaultConstants();
	chassis.initialize();
	catapult.initialize();
	intake.initialize();    
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
    pros::delay(550);
    rightClimbLift.set_value(0);
    leftClimbLift.set_value(0);
     wingL.set_value(0);
    wingR.set_value(0);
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
	controller.clear();
    selector(qualAutons,elimAutons);
	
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
	pros::screen::erase();
	// QUAL_AUTONS "Close", "CloseSafe", "FarScore", "FarTouch"
	// ELIM_AUTONS "Close", "CloseSteal", "Far", "Nothing"
	// 0 - skills; positive - quals; negative - elims
    printf("Selected Auton: %d\n", selectedAuton);

	switch (selectedAuton) {
		case 0:
			pros::screen::print(pros::E_TEXT_MEDIUM, 3, "Skills Selected");
			skills2();
			// inertialTest();
			break;
		case 1: // close side safe quals
            closeSideSafeQual();
			break;
		case 2: // far side touch quals
			farSideTouchQual();
			break;
		case -1: // close side elim
			closeSideStealBowl();
			break;
		case -2: // far side elim 6ball
            farSide6BallElim();
			break;
		case -3: //far side 5 ball rush
            farSideRush();
			break;    
		break;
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
    // startSkillsMacro(); // for driver skills
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	pros::Task autoFireTask(Catapult::controlAutoFireTask);
	pros::Task intakeTask(Intake::controlIntakeTask);
	pros::Task pneumaticTask(controlPneumaticTask);
    // pros::Task wingRightTask(controlRightWing);
    // pros::Task wingLeftTask(controlLeftWing);
    // pros::Task timeTask(Chassis::timeTrack);
	while (true) {
		chassis.controlArcade();
		pros::delay(20);
	}
}
