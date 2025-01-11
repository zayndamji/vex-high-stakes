#include "main.h"

void positive_rush() {
  // -48 - 7 X, -24 - 7 Y, 90 deg
  // -0.7 X, 2.2 Y, 15 deg (-2.2 X, 0.7 Y, 105 deg)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - 2.2, -24 - 7 + 0.7, 90 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    twoWheelOdometry.setPose({53, -61, 90}, false);
  }

  chassis.moveDistance(38, {.exitRange = 1, .angularCorrection = false});
  chassis.waitUntilDistance(32);
  toggle_doinker();
  chassis.waitUntilDone();
  chassis.moveDistance(-10, {.forwards = false, .exitRange = 1}).waitUntilDone();
  toggle_doinker();
  pros::delay(100);

  chassis.turnToHeading(203, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(14);
  toggle_clamp();
  chassis.waitUntilDone();

  intake.setDirection(FORWARDS);
  chassis.moveDistance(33, {.exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-38, -48, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-14, {.forwards = false, .exitRange = 1}).waitUntilDone();
  toggle_clamp();

  chassis.turnToPoint(-32, -45, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-32, -45, {.exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(267, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-12, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-8, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(5);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToPoint(-40, -53, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-40, -53, {.voltMin = 20, .exitRange = 3}).waitUntilDone();
  chassis.moveToPoint(-63, -53, {.exitRange = 1}).waitUntilDone();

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
  chassis.turnToPoint(-20, -56, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-20, -56, {.exitRange = 1}).waitUntilDone();

  return;

  arm.setState(LOADING);
  chassis.moveToPoint(-40, -61, {.voltMin = 127, .exitRange = 3});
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
  chassis.moveToPoint(-24, -24, {.forwards = false, .voltMax = 60, .exitRange = 1})
      .waitUntilDistance(10);
  toggle_clamp();
  chassis.waitUntilDone();

  if (withAllianceStake) {
    intake.setDirection(STOPPED);
    chassis.turnToPoint(-45, -20, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-45, -20, {.exitRange = 2}).waitUntilDone();
    chassis.turnToPoint(-48, -5.5, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-48, -5.5, {.voltMax = 40, .exitRange = 2}).waitUntilDone();
    pros::delay(400);
    chassis.moveToPoint(-48, 6, {.exitRange = 1.5}).waitUntilDone();
    chassis.moveToPoint(-48, 1.5, {.forwards = false, .exitRange = 2}).waitUntilDone();

    chassis.turnToHeading(270, {.voltMax = 60, .exitRange = 1}).waitUntilDone();
    pros::delay(50);

    // // printf("%d\n", front_distance.get_distance());
    // double aimedX = twoWheelOdometry.getPose().x;
    // if (color == 1)
    //   aimedX = -aimedX;
    // aimedX -= (front_distance.get_distance() - 340) / 25.4;
    // chassis.moveToPoint(aimedX, twoWheelOdometry.getPose().y, {.voltMax = 60, .exitRange = 1})
    //     .waitUntilDone();
    // // printf("%d\n", front_distance.get_distance());

    // arm.setState(IDLE_UP);

    // while (front_distance.get_distance() > 290) {
    //   int diff = abs(front_distance.get_distance() - 290);

    //   if (diff > 50) {
    //     chassis.move(50);
    //   } else {
    //     chassis.move(20);
    //   }

    //   // printf("%d\n", front_distance.get_distance());

    //   pros::delay(10);
    // }

    chassis.move(0);
    // printf("%d\n", front_distance.get_distance());

    arm.setState(SCORING_ALLIANCE);
    // printf("%d\n", front_distance.get_distance());
    chassis.turnToHeading(270, {.voltMax = 60, .exitRange = 1}).waitUntilDone();
    // printf("%d\n", front_distance.get_distance());

    // wiggle
    for (int i = 0; i < 2; i++) {
      chassis.move(20, -20);
      pros::delay(100);
      chassis.move(-20, 20);
      pros::delay(100);
    }

    if (matchType == 0) {
      // touch pole
      chassis.moveToPoint(-24, -18, {.forwards = false, .exitRange = 4});
      pros::delay(300);
      arm.setState(IDLE_DOWN);
      chassis.waitUntilDone();
      chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      chassis.moveToPoint(-22, 0, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
    } else {
      // move towards center line
      intake.setDirection(FORWARDS);
      chassis.moveToPoint(-16, -36, {.forwards = false, .exitRange = 2});
      pros::delay(500);
      arm.setState(IDLE_DOWN);
      chassis.waitUntilDone();
    }
  } else {
    if (matchType == 0) {
      // touch pole
      chassis.moveToPoint(-24, -18, {.forwards = false, .exitRange = 4});
      pros::delay(500);
      arm.setState(IDLE_DOWN);
      chassis.waitUntilDone();
      chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      chassis.moveToPoint(-24, 0, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
    } else {
      // move towards center line
      intake.setDirection(FORWARDS);
      chassis.moveToPoint(-16, -36, {.forwards = false, .exitRange = 1});
      pros::delay(500);
      arm.setState(IDLE_DOWN);
      chassis.waitUntilDone();
    }
  }
}

void positive_safe() {
  // -7 X, 7 Y, 270 deg
  // 2.64 X, -1 Y, 41.5 deg (-1 X, 2.64 Y)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 6, -14.36, 270 + twoWheelOdometry.getPose().theta}, false);
  } else {
    twoWheelOdometry.setPose({48 + 6, -14.36, 270}, false);
  }

  arm.setState(ABOVE_SCORING_ALLIANCE);
  pros::delay(500);
  chassis.moveDistance(7.5, {.exitRange = 1}).waitUntilDone();
  arm.setState(SCORING_ALLIANCE);
  pros::delay(600);

  chassis.moveDistance(-7.5, {.forwards = false, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.turnToPoint(-24, -21, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-20, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-14, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(10);
  toggle_clamp();
  chassis.waitUntilDone();

  // turn and intake ring 9
  chassis.turnToPoint(-24, -46, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-24, -46, {.exitRange = 2}).waitUntilDone();
  pros::delay(400);

  // drop goal M2
  toggle_clamp();
  chassis.moveDistance(-8, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.moveDistance(5, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  // clamp onto goal M3 and score ring 9
  chassis.turnToHeading(275, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-8, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-10, {.forwards = false, .voltMax = 40, .voltMin = 5, .exitRange = 2})
      .waitUntilDistance(7);
  toggle_clamp();
  chassis.waitUntilDone();
  pros::delay(400);

  chassis.turnToPoint(-56, -55, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-56, -55, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(215, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(300);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(300);

  chassis.moveDistance(-24, {.forwards = false, .exitRange = 3, .driveClamping = false})
      .waitUntilDone();
  pros::delay(300);
  chassis.moveToPoint(-24, -14, {.forwards = false, .exitRange = 3, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToHeading(0, {.exitRange = 3, .turnClamping = false}).waitUntilDone();
  arm.setState(IDLE_DOWN);
  intake.setDirection(STOPPED);
  chassis.move(50);
  pros::delay(400);
  chassis.move(0);
}