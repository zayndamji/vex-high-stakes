#include "main.h"

void negative_rush() {
  // setup auton 6 X, 1.75 Y
  if (color == RED) {
    twoWheelOdometry.setPose({-54, 25, 270}, false);
  } else {
    twoWheelOdometry.setPose({54, 25, 90}, false);
  }
  arm.setState(ABOVE_LOADING);

  // clamp onto mobile goal 2
  chassis.moveToPoint(-36, 25, {.forwards = false, .voltMax = 127, .voltMin = 40, .exitRange = 1.5})
      .waitUntilDone();
  chassis.moveToPoint(-26, 25, {.forwards = false, .voltMax = 40, .voltMin = 10, .exitRange = 1.5})
      .waitUntilDistance(6);
  toggle_clamp();
  chassis.waitUntilDone();

  // intake ring 2, 3
  chassis.turnToPoint(-10, 39, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-10, 39, {.voltMax = 127, .voltMin = 10, .exitRange = 1.5}).waitUntilDone();
  chassis.turnToPoint(-9, 52, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(200);
  chassis.moveToPoint(-9, 52, {.voltMax = 127, .voltMin = 10, .exitRange = 1.5}).waitUntilDone();
  pros::delay(100);

  // intake ring 1
  chassis.moveToPoint(-14, 36, {.forwards = false, .voltMax = 127, .voltMin = 10, .exitRange = 1.5})
      .waitUntilDone();
  chassis.turnToPoint(-24, 48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, 48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(600);

  if (withAllianceStake) {
    chassis.turnToPoint(-48, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-48, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
    chassis.turnToPoint(-48, 6, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-48, 6, {.voltMax = 40, .voltMin = 10, .exitRange = 1}).waitUntilDone();
    pros::delay(800);

    chassis.moveToPoint(-48, -8, {.voltMax = 127, .voltMin = 10, .exitRange = 1});
    pros::delay(300);
    arm.setState(LOADING);
    chassis.waitUntilDone();
    chassis.moveToPoint(-48, -2, {.forwards = false, .voltMax = 60, .voltMin = 10, .exitRange = 1})
        .waitUntilDone();

    chassis.turnToHeading(270, {.voltMax = 60, .voltMin = 10, .exitRange = 1}).waitUntilDone();
    pros::delay(50);

    double aimedX = twoWheelOdometry.getPose().x;
    if (color == 1)
      aimedX = -aimedX;
    aimedX -= (front_distance.get_distance() - 330) / 25.4;
    chassis
        .moveToPoint(aimedX, twoWheelOdometry.getPose().y,
                     {.voltMax = 60, .voltMin = 10, .exitRange = 1})
        .waitUntilDone();

    arm.setState(IDLE_UP);

    while (front_distance.get_distance() > 290) {
      int diff = abs(front_distance.get_distance() - 290);

      if (diff > 50) {
        chassis.move(40);
      } else {
        chassis.move(20);
      }

      pros::delay(10);
    }

    chassis.move(0);

    arm.setState(SCORING_ALLIANCE);
    chassis.turnToHeading(270, {.voltMax = 60, .voltMin = 10, .exitRange = 1}).waitUntilDone();

    // wiggle
    for (int i = 0; i < 5; i++) {
      chassis.move(20);
      pros::delay(100);
      chassis.move(-20);
      pros::delay(100);
    }

    if (matchType == QUALS) {
      // touch pole
      intake.setDirection(FORWARDS);
      chassis.moveToPoint(-50, 0, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
          .waitUntilDone();
      arm.setState(IDLE_DOWN);
      chassis.turnToPoint(-36, 0, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
      chassis.moveToPoint(-36, 0, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
      chassis.move(40);
      pros::delay(400);
      chassis.move(0);
    } else {
      // go to other side
      intake.setDirection(FORWARDS);
      arm.setState(IDLE_DOWN);
      pros::delay(400);
      chassis.turnToPoint(-62, -36, {.voltMax = 127, .voltMin = 10, .exitRange = 1})
          .waitUntilDone();
      toggle_doinker();
      chassis.moveToPoint(-62, -36, {.voltMax = 127, .voltMin = 10, .exitRange = 1})
          .waitUntilDone();
    }
  } else {
    if (matchType == QUALS) {
      pros::delay(200);

      // touch pole
      chassis.turnToPoint(-24, 12, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
      chassis.moveToPoint(-24, 12, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
      chassis.move(40);
      pros::delay(400);
      chassis.move(0);
    } else {
      pros::delay(5500);
      chassis.turnToPoint(-56, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
      chassis.moveToPoint(-56, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
      intake.setDirection(STOPPED);
      chassis.turnToPoint(-60, -56, {.voltMax = 127, .voltMin = 10, .exitRange = 1})
          .waitUntilDone();
      chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      chassis.moveToPoint(-60, -56, {.voltMax = 127, .voltMin = 10, .exitRange = 1})
          .waitUntilDone();
    }
  }
}

void negative_safe() {
  // setup auton -10 in X from -48 in, -7 in Y from 24 in
  if (color == RED) {
    twoWheelOdometry.setPose({-58, 17, 180}, false);
  } else {
    twoWheelOdometry.setPose({58, 17, 180}, false);
  }

  arm.setState(LOADING);
  chassis.moveToPoint(-58, 8, {.exitRange = 2});
  pros::delay(300);
  intake.setDirection(FORWARDS);
  pros::delay(1000);
  arm.setState(IDLE_UP);
  chassis.waitUntilDone();

  arm.setState(SCORING_ALLIANCE);
  chassis.turnToPoint(-72, 0, {.exitRange = 1}).waitUntilDone();
  pros::delay(400);

  // clamp onto mobile goal 2
  chassis.turnToPoint(-36, 18, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-36, 18, {.forwards = false, .voltMin = 30, .exitRange = 4}).waitUntilDone();
  arm.setState(IDLE_UP);
  chassis.moveToPoint(-25, 26.5, {.forwards = false, .voltMax = 30, .exitRange = 2})
      .waitUntilDistance(10);
  toggle_clamp();
  chassis.waitUntilDone();

  // intake ring 2
  chassis.turnToPoint(-11, 40, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-11, 40, {.exitRange = 2}).waitUntilDone();
  pros::delay(500);
  chassis.turnToPoint(-9, 51, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-9, 51, {.exitRange = 2}).waitUntilDone();

  // intake ring 1
  chassis.moveToPoint(-14, 36, {.forwards = false, .exitRange = 2}).waitUntilDone();
  chassis.turnToPoint(-24, 48, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, 48, {.exitRange = 2}).waitUntilDone();

  if (withAllianceStake) {
    // intake stack
    chassis.turnToPoint(-48, 24, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-48, 24, {.exitRange = 2}).waitUntilDone();
    chassis.turnToPoint(-48, 4, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-48, 4, {.voltMax = 40, .exitRange = 2}).waitUntilDone();
    chassis.moveToPoint(-48, -10, {.exitRange = 2}).waitUntilDone();

    if (matchType == 0) {
      // touch ladder
      chassis.moveToPoint(-48, 0, {.forwards = false, .exitRange = 1}).waitUntilDone();
      pros::delay(300);
      chassis.turnToPoint(-32, 0, {.exitRange = 1}).waitUntilDone();
      chassis.moveToPoint(-32, 0, {.exitRange = 1}).waitUntilDone();
      chassis.move(40);
      pros::delay(400);
      chassis.move(0);
      arm.setState(IDLE_DOWN);
    } else {
      // move back from alliance stake
      chassis.moveToPoint(-48, 12, {.exitRange = 2}).waitUntilDone();
      pros::delay(1000);
      arm.setState(IDLE_DOWN);

      // drive to other side
      chassis.turnToPoint(-60, -56, {.exitRange = 1}).waitUntilDone();
      chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      chassis.moveToPoint(-60, -56, {.exitRange = 2}).waitUntilDone();
      arm.setState(IDLE_DOWN);
    }
  } else {
    if (matchType == 0) {
      pros::delay(600);

      // touch ladder
      chassis.turnToPoint(-24, 12, {.exitRange = 1}).waitUntilDone();
      pros::delay(400);
      arm.setState(IDLE_DOWN);
      chassis.moveToPoint(-24, 12, {.exitRange = 2}).waitUntilDone();
      chassis.turnToPoint(-24, 0, {.exitRange = 1}).waitUntilDone();
      chassis.move(40);
      pros::delay(400);
      chassis.move(0);
    } else {
      pros::delay(3500);
      chassis.turnToPoint(-56, 24, {.exitRange = 1}).waitUntilDone();
      arm.setState(IDLE_DOWN);
      chassis.moveToPoint(-56, 24, {.exitRange = 2}).waitUntilDone();
      intake.setDirection(STOPPED);
      chassis.turnToPoint(-60, -56, {.exitRange = 1}).waitUntilDone();
      chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      chassis.moveToPoint(-60, -56, {.exitRange = 2}).waitUntilDone();
    }
  }
}