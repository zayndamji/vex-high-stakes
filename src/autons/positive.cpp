#include "barc/arm.hpp"
#include "barc/exitCondition.hpp"
#include "barc/intake.hpp"
#include "config.hpp"
#include "main.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"

void positive_rush_red_old() {
  // -48 - 7 X, -24 - 7 Y, 90 deg
  // -0.7 X, 2.2 Y, 13.7 deg
  // -0.7 X, 2.2 Y, 13.5 deg (with neutral stake)
  twoWheelOdometry.setPose({-48 - 7 + 2.2, -24 - 7 + 0.7, 90 + twoWheelOdometry.getPose().theta},
                           false);

  if (withAllianceStake) {
    arm.setState(SCORING_NEUTRAL);
  }

  chassis.moveDistance(38, {.exitRange = 1, .angularCorrection = false});
  chassis.waitUntilDistance(31);
  toggle_doinker();
  chassis.waitUntilDone();

  chassis.moveDistance(-10, {.forwards = false, .exitRange = 1, .timeout = 15000}).waitUntilDone();
  toggle_doinker();
  pros::delay(100);

  chassis.turnToPoint(-24, -24, {.forwards = false, .exitRange = 1}).waitUntilDone();
  // chassis.turnToHeading(203, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(14);
  toggle_clamp();
  chassis.waitUntilDone();

  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-23.5, -50, {.exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-30, -43, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-16, {.forwards = false, .exitRange = 1});
  chassis.waitUntilDistance(11);
  intake.setDirection(REVERSE);
  chassis.waitUntilDone();
  intake.setDirection(REVERSE);
  toggle_clamp();

  if (!withAllianceStake) {
    chassis.turnToPoint(-28, -47.5, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-28, -47.5, {.exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(270, {.forwards = false, .exitRange = 1}).waitUntilDone();
    chassis.moveDistance(-8, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
    chassis.moveDistance(-12, {.forwards = false, .voltMax = 40, .exitRange = 1});
    chassis.waitUntilDistance(9);
    toggle_clamp();
    chassis.waitUntilDone();
  } else {
    chassis.turnToPoint(-28, -46, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-28, -46, {.exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(270, {.forwards = false, .exitRange = 1}).waitUntilDone();
    chassis.moveDistance(-7, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
    chassis.moveDistance(-10, {.forwards = false, .voltMax = 40, .exitRange = 1});
    chassis.waitUntilDistance(8);
    toggle_clamp();
    chassis.waitUntilDone();
  }

  chassis.turnToPoint(-40, -56, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-40, -56, {.voltMin = 20, .exitRange = 3}).waitUntilDone();
  chassis.moveToPoint(-55.5, -53.5, {.exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(215, {.exitRange = 1}).waitUntilDone();
  // pros::delay(400);
  intake.setDirection(REVERSE);
  chassis.move(55);
  pros::delay(700);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(400);

  chassis.moveDistance(-12, {.forwards = false, .exitRange = 3}).waitUntilDone();
  chassis.turnToPoint(-13, -61, {.exitRange = 1}).waitUntilDone();
  if (withAllianceStake) {
    arm.setState(IDLE_UP);
  }
  chassis.moveToPoint(-13, -61, {.exitRange = 1}).waitUntilDone();

  if (withAllianceStake) {
    chassis.turnToHeading(135, {.exitRange = 1}).waitUntilDone();
    arm.setState(SCORING_NEUTRAL);
    chassis.move(30);
    pros::delay(500);
    chassis.move(0);
  }
}

void positive_rush_red() {
  // -24 - 24 - 7 X, -48 - 7 Y, 90 deg
  // 30.3 X, 2.3 Y, -20 deg
  twoWheelOdometry.setPose({-48 - 7 + 2.3, -24 - 7 - 30.3, 90 + twoWheelOdometry.getPose().theta},
                           false);

  if (withAllianceStake) {
    arm.setState(SCORING_NEUTRAL);
  }

  chassis.moveDistance(34, {.exitRange = 1, .angularCorrection = false});
  chassis.waitUntilDistance(11);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDistance(29);
  toggle_doinker();
  chassis.waitUntilDone();

  if (!withAllianceStake) {
    chassis.moveDistance(-12, {.forwards = false, .exitRange = 1});
    chassis.waitUntilDistance(2);
    intake.setDirection(STOPPED);
    chassis.waitUntilDone();
  } else {
    chassis.moveDistance(-12, {.forwards = false, .exitRange = 1});
    chassis.waitUntilDistance(2);
    intake.setDirection(STOPPED);
    chassis.waitUntilDone();
  }
  toggle_doinker();
  pros::delay(100);

  chassis.turnToPoint(-12, -53, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-17, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(15);
  toggle_clamp();
  chassis.waitUntilDone();

  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-27, -41, {.exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(115, {.voltMax = 80, .exitRange = 3}).waitUntilDone();
  toggle_clamp();
  chassis.moveToPoint(-54, -34, {.forwards = false, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(-36, -36, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(-24, -24, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-16, {.forwards = false, .voltMax = 50, .exitRange = 1});
  chassis.waitUntilDistance(14);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToPoint(-48, -48, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-48, -48, {.exitRange = 1}).waitUntilDone();
  pros::delay(400);

  chassis.turnToHeading(225, {.exitRange = 2, .timeout = 300}).waitUntilDone();
  intake.setDirection(REVERSE);
  chassis.move(45);
  pros::delay(700);
  intake.setDirection(FORWARDS);
  pros::delay(400);

  // chassis.moveDistance(-8, {.forwards = false, .exitRange = 3}).waitUntilDone();
  // intake.setDirection(STOPPED);
  // chassis.turnToPoint(-12, -56, {.exitRange = 1}).waitUntilDone();
  // intake.setDirection(FORWARDS);
  // if (withAllianceStake) {
  //   arm.setState(IDLE_UP);
  // }
  // chassis.moveToPoint(-12, -56, {.voltMax = 80, .exitRange = 1}).waitUntilDone();

  chassis.moveDistance(-6, {.forwards = false, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToPoint(-24, 0, {.exitRange = 3, .turnClamping = false}).waitUntilDone();
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  arm.setState(IDLE_DOWN);
  chassis.moveDistance(45, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.move(50);
  pros::delay(500);
  chassis.move(0);

  if (withAllianceStake) {
    chassis.turnToHeading(140, {.exitRange = 1}).waitUntilDone();
    arm.setState(TOP_OF_NEUTRAL);
    chassis.move(30);
    pros::delay(500);
    chassis.move(0);
  }
}

void positive_rush_blue_old() {
  // -48 - 7 X, -24 - 7 Y, 90 deg
  // -3.8 X, 2.4 Y, -20 deg
  twoWheelOdometry.setPose({48 + 7 - 2.4, -24 - 7 - 3.8, 270 + twoWheelOdometry.getPose().theta},
                           false);

  if (withAllianceStake) {
    arm.setState(SCORING_NEUTRAL);
  }

  chassis.moveDistance(35, {.exitRange = 1, .angularCorrection = false});
  chassis.waitUntilDistance(11);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDistance(29);
  toggle_doinker();
  chassis.waitUntilDone();

  if (!withAllianceStake) {
    chassis.moveDistance(-12, {.forwards = false, .exitRange = 1});
    chassis.waitUntilDistance(2);
    intake.setDirection(STOPPED);
    chassis.waitUntilDone();
  } else {
    intake.setDirection(STOPPED);
    chassis.moveDistance(-12, {.forwards = false, .exitRange = 1}).waitUntilDone();
  }
  toggle_doinker();
  pros::delay(100);

  chassis.turnToHeading(203, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-20, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(16);
  toggle_clamp();
  chassis.waitUntilDone();

  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-23.5, -50, {.exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-30, -43, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-16, {.forwards = false, .exitRange = 1});
  chassis.waitUntilDistance(11);
  intake.setDirection(REVERSE);
  chassis.waitUntilDone();
  intake.setDirection(REVERSE);
  toggle_clamp();

  if (!withAllianceStake) {
    chassis.turnToPoint(-28, -47.5, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-28, -47.5, {.exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(270, {.forwards = false, .exitRange = 1}).waitUntilDone();
    chassis.moveDistance(-8, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
    chassis.moveDistance(-12, {.forwards = false, .voltMax = 40, .exitRange = 1});
    chassis.waitUntilDistance(9);
    toggle_clamp();
    chassis.waitUntilDone();
  } else {
    chassis.turnToPoint(-28, -44, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-28, -44, {.exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(270, {.forwards = false, .exitRange = 1}).waitUntilDone();
    chassis.moveDistance(-7, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
    chassis.moveDistance(-10, {.forwards = false, .voltMax = 40, .exitRange = 1});
    chassis.waitUntilDistance(8);
    toggle_clamp();
    chassis.waitUntilDone();
  }

  chassis.turnToPoint(-40, -57, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-40, -57, {.voltMin = 20, .exitRange = 3}).waitUntilDone();
  chassis.moveToPoint(-56, -53.5, {.exitRange = 1}).waitUntilDone();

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
  chassis.turnToPoint(-12, -57, {.exitRange = 1}).waitUntilDone();
  if (withAllianceStake) {
    arm.setState(IDLE_UP);
  }
  chassis.moveToPoint(-12, -57, {.exitRange = 1}).waitUntilDone();

  if (withAllianceStake) {
    chassis.turnToHeading(135, {.exitRange = 1}).waitUntilDone();
    chassis.move(25);
    pros::delay(400);
    arm.setState(SCORING_NEUTRAL);
    pros::delay(100);
    chassis.move(0);
  }
}

void positive_rush_blue() {
  // -48 - 7 X, -24 - 7 Y, 90 deg
  // -3.8 X, 2.4 Y, -20.5 deg
  twoWheelOdometry.setPose({48 + 7 - 2.4, -24 - 7 - 3.8, 270 + twoWheelOdometry.getPose().theta},
                           false);

  if (withAllianceStake) {
    arm.setState(SCORING_NEUTRAL);
  }

  chassis.moveDistance(35, {.exitRange = 1, .angularCorrection = false});
  chassis.waitUntilDistance(11);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDistance(29);
  toggle_doinker();
  chassis.waitUntilDone();

  if (!withAllianceStake) {
    chassis.moveDistance(-12, {.forwards = false, .exitRange = 1});
    chassis.waitUntilDistance(2);
    intake.setDirection(STOPPED);
    chassis.waitUntilDone();
  } else {
    intake.setDirection(STOPPED);
    chassis.moveDistance(-12, {.forwards = false, .exitRange = 1}).waitUntilDone();
  }
  toggle_doinker();
  pros::delay(100);

  chassis.turnToPoint(-12, -46, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-16, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(14);
  toggle_clamp();
  chassis.waitUntilDone();

  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-40, -34, {.exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(100, {.voltMax = 80, .exitRange = 3}).waitUntilDone();
  toggle_clamp();
  chassis.moveToPoint(-54, -34, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-40, -40, {.exitRange = 1}).waitUntilDone();

  chassis.turnToPoint(-24, -24, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMax = 50, .exitRange = 1});
  chassis.waitUntilDistance(16);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToPoint(-48, -48, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-48, -48, {.exitRange = 1}).waitUntilDone();
  pros::delay(400);

  chassis.turnToHeading(225, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(900);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(400);

  chassis.moveDistance(-9, {.forwards = false, .exitRange = 3}).waitUntilDone();
  chassis.turnToPoint(-12.5, -62, {.exitRange = 1}).waitUntilDone();
  if (withAllianceStake) {
    arm.setState(IDLE_UP);
  }
  chassis.moveToPoint(-12.5, -62, {.voltMax = 80, .exitRange = 1}).waitUntilDone();

  if (withAllianceStake) {
    chassis.turnToHeading(135, {.exitRange = 1}).waitUntilDone();
    arm.setState(TOP_OF_NEUTRAL);
    chassis.move(30);
    pros::delay(500);
    chassis.move(0);
  }
}

void positive_safe() {
  // -7 X, -7 Y, 270 deg
  // 2.5 X, 5.5 Y, 55 deg
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              -24 + 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // -2.5 X, 5.5 Y, -55 deg
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              -24 + 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  arm.setState(SCORING_ALLIANCE);
  chassis.moveDistance(2, {.exitRange = 1});
  pros::delay(500);
  chassis.waitUntilDone();

  chassis.moveToPoint(-37, -23, {.forwards = false, .voltMin = 90, .exitRange = 1}).waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.moveToPoint(-23, -24, {.forwards = false, .voltMax = 60, .exitRange = 1});
  chassis.waitUntilDistance(8);
  toggle_clamp();
  chassis.waitUntilDone();

  // turn and intake ring 9
  chassis.turnToPoint(-24, -47, {.voltMax = 70, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-24, -47, {.exitRange = 1}).waitUntilDone();
  pros::delay(700);

  // drop goal M2
  toggle_clamp();
  chassis.moveDistance(-13, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(4, {.exitRange = 1}).waitUntilDone();

  // clamp onto goal M3 and score ring 9
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(8, {.exitRange = 1}).waitUntilDone();
  toggle_doinker();
  pros::delay(200);
  chassis.moveDistance(-11, {.forwards = false, .exitRange = 1}).waitUntilDone();
  toggle_doinker();
  pros::delay(100);

  chassis.turnToHeading(285, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMax = 50, .exitRange = 1});
  chassis.waitUntilDistance(16);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToPoint(-48, -48, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-48, -48, {.exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(215, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.move(80);
  pros::delay(300);
  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(500);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(500);

  chassis.moveDistance(-6, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-24, 0, {.exitRange = 3, .turnClamping = false}).waitUntilDone();
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  arm.setState(IDLE_DOWN);
  chassis.moveDistance(45, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.move(40);
  pros::delay(700);
  chassis.move(0);
}

void positive_safe_old() {
  // -7 X, -7 Y, 270 deg
  // 1.7 X, -1 Y, -42 deg (1 X, 1.7 Y)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              -24 + 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // -1.7 X, -1 Y, -43 deg (-1 X, 1.7 Y)
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              -24 + 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  // arm.setState(LOWEST_POSITION);
  // pros::delay(2500);
  arm.setState(ABOVE_SCORING_ALLIANCE);
  pros::delay(200);
  chassis.moveDistance(6.5, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_ALLIANCE);
  pros::delay(300);

  chassis.moveDistance(-6.5, {.forwards = false, .exitRange = 1}).waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.turnToPoint(-24, -23, {.forwards = false}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMin = 50, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-12, {.forwards = false, .voltMax = 50, .exitRange = 1});
  chassis.waitUntilDistance(10);
  toggle_clamp();
  chassis.waitUntilDone();

  // turn and intake ring 9
  chassis.turnToPoint(-24, -47, {.voltMax = 70, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-24, -47, {.exitRange = 1}).waitUntilDone();
  pros::delay(700);

  // drop goal M2
  toggle_clamp();
  chassis.moveDistance(-6, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(3.5, {.exitRange = 1}).waitUntilDone();

  // clamp onto goal M3 and score ring 9
  chassis.turnToHeading(273, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-8, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-11, {.forwards = false, .voltMax = 40, .voltMin = 5, .exitRange = 2})
      .waitUntilDistance(8.5);
  toggle_clamp();
  chassis.waitUntilDone();
  pros::delay(300);
  chassis.moveDistance(7, {.exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(-36, -57, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-36, -57, {.voltMin = 40, .exitRange = 3, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(-56, -52, {.voltMax = 60, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();

  chassis.turnToHeading(215, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  intake.setDirection(REVERSE);
  chassis.move(45);
  pros::delay(700);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(600);

  chassis.moveDistance(-6, {.forwards = false, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToPoint(-24, 0, {.exitRange = 3, .turnClamping = false}).waitUntilDone();
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  arm.setState(IDLE_DOWN);
  chassis.moveDistance(45, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.move(50);
  pros::delay(500);
  chassis.move(0);
}