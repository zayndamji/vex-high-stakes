#include "main.h"

void positive_rush() {
  // setup auton -5 X, -13 Y
  twoWheelOdometry.setPose({-53, -61, 90}, false);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

  arm.setState(LOADING);
  chassis.moveToPoint(-40, -61, {.voltMax = 127, .voltMin = 127, .exitRange = 3});
  pros::delay(200);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();

  if (color == RED) {
    chassis.moveToPoint(-16.5, -56.5, {.exitRange = 2});
    pros::delay(300);
    intake.setDirection(REVERSE);
    pros::delay(40);
    intake.setDirection(STOPPED);
    arm.setState(IDLE_UP);
    chassis.waitUntilDone();

    chassis.turnToHeading(22, {.exitRange = 2});
    pros::delay(150);
    toggle_doinker();
    chassis.waitUntilDone();

    chassis.turnToHeading(335, {.voltMax = 60, .exitRange = 2}).waitUntilDone();
    toggle_doinker();
    chassis.turnToHeading(355, {.exitRange = 1}).waitUntilDone();
  } else {
    chassis.moveToPoint(-15.5, -55.5, {.exitRange = 2});
    pros::delay(300);
    intake.setDirection(REVERSE);
    pros::delay(40);
    intake.setDirection(STOPPED);
    arm.setState(IDLE_UP);
    chassis.waitUntilDone();

    chassis.turnToHeading(75, {.exitRange = 1});
    pros::delay(200);
    toggle_doinker();
    pros::delay(300);
    chassis.waitUntilDone();

    chassis.turnToHeading(20, {.voltMax = 60, .exitRange = 2}).waitUntilDone();
    toggle_doinker();
    chassis.turnToHeading(35, {.exitRange = 1}).waitUntilDone();
  }

  intake.setDirection(FORWARDS);
  chassis.turnToPoint(-24, -48, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, -48, {.exitRange = 2}).waitUntilDone();
  intake.setDirection(STOPPED);

  chassis.turnToPoint(-10, -42, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-10, -42, {.forwards = false, .voltMax = 50, .exitRange = 2})
      .waitUntilDistance(10);
  toggle_clamp();
  chassis.waitUntilDone();
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-24, -48, {.exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-40, -34, {.exitRange = 2}).waitUntilDone();
  toggle_clamp();
  chassis.moveToPoint(-40, -34, {.exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(-24, -24, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, -24, {.forwards = false, .voltMax = 60, .exitRange = 2})
      .waitUntilDistance(10);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.moveToPoint(-56, -40, {.exitRange = 2}).waitUntilDone();
  toggle_doinker();
  chassis.turnToHeading(200, {.exitRange = 2}).waitUntilDone();

  chassis.move(60);
  pros::delay(600);
  chassis.move(0);

  chassis.turnToHeading(110, {.exitRange = 2}).waitUntilDone();

  chassis.move(60);
  pros::delay(600);
  chassis.move(0);
}