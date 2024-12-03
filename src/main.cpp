#include "main.h"

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
  imu.reset();
  while (imu.is_calibrating()) {
    pros::delay(100);
  }
  printf("Inertial calibrated.\n");

  twoWheelOdometry.run();
  chassis.run();
  intake.run();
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
  chassis.setMovementsEnabled(true);
  intake.setTaskEnabled(true);
  intake.setColorSortEnabled(true);

  twoWheelOdometry.setPose({-48, 48, 90}, false);

  chassis.queue({.type = MOVE_TO_POINT,
                 .x = 0,
                 .y = 48,
                 .maxSpeed = 80,
                 .minSpeed = 80,
                 .earlyExitRange = 4});
  chassis.queue({.type = MOVE_TO_POINT,
                 .x = 36,
                 .y = 24,
                 .maxSpeed = 80,
                 .minSpeed = 0,
                 .earlyExitRange = 0});
  chassis.waitUntilDone(2);
  chassis.stop();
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
  chassis.setMovementsEnabled(false);
  intake.setTaskEnabled(false);
  intake.setColorSortEnabled(false);

  pros::Controller controller(pros::E_CONTROLLER_MASTER);

  uint32_t last = pros::c::millis();
  while (true) {
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
      intake.setDirection(FORWARDS);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
      intake.setDirection(REVERSE);
    } else {
      intake.setDirection(STOPPED);
    }

    intake.move();

    if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
      arm.setEnabled(true);
      arm.setState(arm.nextState());
    }

    if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
      arm.setEnabled(true);
      arm.setState(arm.prevState());
    }

    if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
      arm.setEnabled(true);
      arm.setState(SCORING_NEUTRAL);
    }

    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
      arm.setEnabled(false);
      arm.move(127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
      arm.setEnabled(false);
      arm.move(-127);
    } else {
      if (!arm.isEnabled()) {
        arm.move(0);
      }
    }

    if (arm.isEnabled()) {
      arm.moveArm();
    }

    int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int leftX = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X);

    chassis.arcade(leftY, leftX);

    pros::c::task_delay_until(&last, 10);
  }
}