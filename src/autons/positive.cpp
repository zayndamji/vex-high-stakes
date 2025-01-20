#include "main.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"

void positive_rush() {
  // -48 - 7 X, -24 - 7 Y, 90 deg
  // -0.7 X, 2.2 Y, 14 deg (-2.2 X, 0.7 Y, 105 deg)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 + 2.2, -24 - 7 + 0.7, 90 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // -4.0 X, 2.7 Y, -20 deg
    twoWheelOdometry.setPose({48 + 7 - 2.7, -24 - 7 - 4.0, 270 + twoWheelOdometry.getPose().theta},
                             false);
  }

  if (color == RED) {
    chassis.moveDistance(38, {.exitRange = 1, .angularCorrection = false});
    chassis.waitUntilDistance(32);
    toggle_doinker();
    chassis.waitUntilDone();

    chassis.moveDistance(-10, {.forwards = false, .exitRange = 1, .timeout = 15000})
        .waitUntilDone();
    toggle_doinker();
    pros::delay(100);

    chassis.turnToPoint(-24, -24, {.forwards = false, .exitRange = 1}).waitUntilDone();
    // chassis.turnToHeading(203, {.exitRange = 1}).waitUntilDone();
    chassis.moveDistance(-18, {.forwards = false, .voltMax = 40, .exitRange = 1});
    chassis.waitUntilDistance(14);
    toggle_clamp();
    chassis.waitUntilDone();
  } else {
    chassis.moveDistance(34, {.exitRange = 1, .angularCorrection = false});
    chassis.waitUntilDistance(11);
    intake.setDirection(FORWARDS);
    chassis.waitUntilDistance(28);
    toggle_doinker();
    chassis.waitUntilDone();

    chassis.moveDistance(-11, {.forwards = false, .exitRange = 1});
    chassis.waitUntilDistance(2);
    intake.setDirection(STOPPED);
    chassis.waitUntilDone();
    toggle_doinker();
    pros::delay(100);

    chassis.turnToHeading(203, {.exitRange = 1}).waitUntilDone();
    chassis.moveDistance(-20, {.forwards = false, .voltMax = 40, .exitRange = 1});
    chassis.waitUntilDistance(16);
    toggle_clamp();
    chassis.waitUntilDone();
  }

  intake.setDirection(FORWARDS);
  chassis.moveDistance(33, {.exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-30, -48, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(4, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-19, {.forwards = false, .exitRange = 1});
  chassis.waitUntilDistance(14);
  intake.setDirection(REVERSE);
  chassis.waitUntilDone();
  intake.setDirection(REVERSE);
  toggle_clamp();

  chassis.turnToPoint(-28, -47.5, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-28, -47.5, {.exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(270, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-8, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-12, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(9);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToPoint(-36, -55, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-36, -55, {.voltMin = 20, .exitRange = 3}).waitUntilDone();
  chassis.moveToPoint(-59, -53, {.exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(215, {.exitRange = 1}).waitUntilDone();
  pros::delay(400);
  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(500);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(400);

  chassis.moveDistance(-12, {.forwards = false, .exitRange = 3}).waitUntilDone();
  chassis.turnToPoint(-16, -56, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-16, -56, {.exitRange = 1}).waitUntilDone();
}

void positive_safe() {
  // -7 X, -7 Y, 270 deg
  // 1.7 X, -1 Y, -42 deg (1 X, 1.7 Y)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              -24 + 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // -1.7 X, -1 Y, -42 deg (-1 X, 1.7 Y)
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              -24 + 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  arm.setState(ABOVE_SCORING_ALLIANCE);
  pros::delay(200);
  chassis.moveDistance(7.5, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
  arm.setState(SCORING_ALLIANCE);
  pros::delay(300);

  chassis.moveDistance(-7.5, {.forwards = false, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.turnToPoint(-24, -22, {.forwards = false}).waitUntilDone();
  chassis
      .moveDistance(-18, {.forwards = false, .voltMin = 50, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.moveDistance(-14,
                       {.forwards = false, .voltMax = 50, .exitRange = 1, .driveClamping = false});
  chassis.waitUntilDistance(11);
  toggle_clamp();
  chassis.waitUntilDone();

  // turn and intake ring 9
  chassis.turnToPoint(-24, -46, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-24, -46, {.exitRange = 2}).waitUntilDone();
  pros::delay(700);

  // drop goal M2
  toggle_clamp();
  chassis.moveDistance(-6, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.moveDistance(3, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  // clamp onto goal M3 and score ring 9
  chassis.turnToHeading(275, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-8, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-9, {.forwards = false, .voltMax = 40, .voltMin = 5, .exitRange = 2})
      .waitUntilDistance(6.5);
  toggle_clamp();
  chassis.waitUntilDone();
  pros::delay(300);
  chassis.moveDistance(5, {.exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(-30, -56, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-30, -56, {.voltMin = 60, .exitRange = 3, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(-56, -54, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(215, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(300);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(300);

  chassis.moveDistance(-24, {.forwards = false, .exitRange = 3, .driveClamping = false})
      .waitUntilDone();
  pros::delay(1000);
  chassis.turnToPoint(-24, 0, {.exitRange = 3, .turnClamping = false}).waitUntilDone();
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  arm.setState(IDLE_DOWN);
  intake.setDirection(STOPPED);
  chassis.moveDistance(30, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  chassis.move(50);
  pros::delay(500);
  chassis.move(0);
}