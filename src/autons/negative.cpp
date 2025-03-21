#include "barc/intake.hpp"
#include "config.hpp"
#include "main.h"
#include "pros/motors.h"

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

    // double aimedX = twoWheelOdometry.getPose().x;
    // if (color == 1)
    //   aimedX = -aimedX;
    // aimedX -= (front_distance.get_distance() - 330) / 25.4;
    // chassis
    //     .moveToPoint(aimedX, twoWheelOdometry.getPose().y,
    //                  {.voltMax = 60, .voltMin = 10, .exitRange = 1})
    //     .waitUntilDone();

    // arm.setState(IDLE_UP);

    // while (front_distance.get_distance() > 290) {
    //   int diff = abs(front_distance.get_distance() - 290);

    //   if (diff > 50) {
    //     chassis.move(40);
    //   } else {
    //     chassis.move(20);
    //   }

    //   pros::delay(10);
    // }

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
  // -7 X, -7 Y, 270 deg
  // -2.7 X, 5.7 Y, -58 deg
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              24 - 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // 1.7 X, -1 Y, 41.6 deg
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              24 - 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  arm.setState(SCORING_ALLIANCE);
  chassis.moveDistance(2, {.exitRange = 1});
  pros::delay(500);
  chassis.waitUntilDone();

  chassis.moveToPoint(-37, 23, {.forwards = false, .voltMin = 90, .exitRange = 1}).waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.moveToPoint(-22, 24, {.forwards = false, .voltMax = 70, .exitRange = 1});
  chassis.waitUntilDistance(9);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToHeading(28, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-10, 43, {.exitRange = 2}).waitUntilDone();
  chassis.turnToPoint(-9, 54, {.exitRange = 4}).waitUntilDone();
  chassis.moveToPoint(-9, 54, {.exitRange = 1}).waitUntilDone();

  chassis.moveToPoint(-16, 36, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, 48, {.voltMin = 50, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-56.5, 56.5, {.exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(315, {.exitRange = 1}).waitUntilDone();

  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(400);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(600);
  chassis.moveDistance(-6, {.forwards = false, .exitRange = 1}).waitUntilDone();

  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(400);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(600);
  chassis.moveDistance(-8, {.forwards = false, .exitRange = 1}).waitUntilDone();

  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(400);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(450);
  chassis.moveDistance(-8, {.forwards = false, .exitRange = 3}).waitUntilDone();

  if (withAllianceStake) {
    chassis.turnToPoint(-52, 18, {.exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-52, 18, {.voltMin = 80, .exitRange = 1}).waitUntilDone();
    chassis.moveToPoint(-48, 2, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
    pros::delay(200);
    chassis.moveToPoint(-48, -12, {.exitRange = 1}).waitUntilDone();
    pros::delay(600);
    intake.setDirection(STOPPED);
  } else {
  }

  return;

  if (withAllianceStake) {
    chassis.moveToPoint(-51, 30, {.forwards = false, .exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(180, {.voltMax = 70, .exitRange = 1}).waitUntilDone();
    chassis
        .moveDistance(11, {.voltMin = 30, .exitRange = 2}, twoWheelOdometry.getPose().x,
                      twoWheelOdometry.getPose().y, 180)
        .waitUntilDone();
    chassis.moveDistance(7, {.voltMax = 30, .exitRange = 2}).waitUntilDone();
    pros::delay(400);
    chassis.moveDistance(14, {.voltMax = 60, .exitRange = 2}).waitUntilDone();
    if (matchType == QUALS) {
      chassis.moveToPoint(-48, 2, {.forwards = false, .exitRange = 2}).waitUntilDone();
      chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
      chassis.move(60);
      pros::delay(500);
      chassis.move(0);
    } else {
      // move back from alliance stake
      // chassis.moveToPoint(-48, 12, {.exitRange = 2}).waitUntilDone();
      // pros::delay(1000);
      // arm.setState(IDLE_DOWN);

      // drive to other sides
      // chassis.turnToPoint(-56, -56, {.exitRange = 1}).waitUntilDone();
      // chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      // chassis.moveToPoint(-56, -56, {.exitRange = 2});
      // chassis.waitUntilDistance(20);
      // intake.setDirection(STOPPED);
      // arm.setState(IDLE_DOWN);
      // chassis.waitUntilDone();
    }
  } else {
    if (matchType == QUALS) {
      if (color == RED) {
        // touch ladder
        chassis.turnToPoint(-24, 24, {.forwards = false, .exitRange = 1}).waitUntilDone();
        pros::delay(400);
        chassis.moveToPoint(-24, 24, {.forwards = false, .exitRange = 2}).waitUntilDone();
        arm.setState(IDLE_DOWN);
        chassis.turnToPoint(-24, 0, {.exitRange = 1}).waitUntilDone();
        chassis.move(50);
        pros::delay(400);
        chassis.move(0);
      } else {
        // touch ladder
        chassis.moveToPoint(-48, 48, {.forwards = false, .exitRange = 1}).waitUntilDone();
        pros::delay(600);
        arm.setState(IDLE_DOWN);
        chassis.moveToPoint(-26, 24, {.forwards = false, .exitRange = 2}).waitUntilDone();
        chassis.turnToHeading(180, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
        chassis.move(50);
        pros::delay(400);
        chassis.move(0);
      }
    } else {
    }
  }
}

void negative_safe_old() {
  // -7 X, -7 Y, 270 deg
  // -1.7 X, -1 Y, -45 deg (1 X, -1.7 Y)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              24 - 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // 1.7 X, -1 Y, 41.6 deg
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              24 - 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  arm.setState(SCORING_ALLIANCE);
  chassis.moveDistance(7, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  pros::delay(300);

  chassis.moveDistance(-7, {.forwards = false, .exitRange = 1}).waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.moveToPoint(-30, 22, {.forwards = false, .voltMax = 110, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-12, {.forwards = false, .voltMax = 40, .exitRange = 1}).waitUntilDone();
  chassis.waitUntilDistance(9);
  toggle_clamp();
  chassis.waitUntilDone();

  // intake ring 2
  chassis.turnToHeading(26, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  pros::delay(100);
  intake.setDirection(FORWARDS);
  chassis
      .moveDistance(18,
                    {
                        .exitRange = 2,
                        .angularCorrection = false,
                    })
      .waitUntilDone();
  chassis.turnToHeading(3, {.exitRange = 3}).waitUntilDone();
  chassis.moveDistance(12, {.exitRange = 1}).waitUntilDone();

  // intake ring 1
  chassis.moveDistance(-16, {.forwards = false, .exitRange = 3}).waitUntilDone();
  chassis.turnToPoint(-24, 48, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(16, {.exitRange = 3}).waitUntilDone();
  intake.setDirection(STOPPED);

  intake.setDirection(FORWARDS);
  chassis.moveDistance(-5, {.exitRange = 2}).waitUntilDone();
  chassis.turnToPoint(-54, 54, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-54, 54, {.exitRange = 1});
  intake.setDirection(barc::REVERSE);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  chassis.turnToHeading(315, {.exitRange = 2}).waitUntilDone();

  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(700);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(400);

  if (withAllianceStake) {
    chassis.moveToPoint(-51, 30, {.forwards = false, .exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(180, {.voltMax = 70, .exitRange = 1}).waitUntilDone();
    chassis
        .moveDistance(11, {.voltMin = 30, .exitRange = 2}, twoWheelOdometry.getPose().x,
                      twoWheelOdometry.getPose().y, 180)
        .waitUntilDone();
    chassis.moveDistance(7, {.voltMax = 30, .exitRange = 2}).waitUntilDone();
    pros::delay(400);
    chassis.moveDistance(14, {.voltMax = 60, .exitRange = 2}).waitUntilDone();
    if (matchType == QUALS) {
      chassis.moveToPoint(-48, 2, {.forwards = false, .exitRange = 2}).waitUntilDone();
      chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
      chassis.move(60);
      pros::delay(500);
      chassis.move(0);
    } else {
      // move back from alliance stake
      // chassis.moveToPoint(-48, 12, {.exitRange = 2}).waitUntilDone();
      // pros::delay(1000);
      // arm.setState(IDLE_DOWN);

      // drive to other sides
      // chassis.turnToPoint(-56, -56, {.exitRange = 1}).waitUntilDone();
      // chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      // chassis.moveToPoint(-56, -56, {.exitRange = 2});
      // chassis.waitUntilDistance(20);
      // intake.setDirection(STOPPED);
      // arm.setState(IDLE_DOWN);
      // chassis.waitUntilDone();
    }
  } else {
    if (matchType == QUALS) {
      if (color == RED) {
        // touch ladder
        chassis.turnToPoint(-24, 24, {.forwards = false, .exitRange = 1}).waitUntilDone();
        pros::delay(400);
        chassis.moveToPoint(-24, 24, {.forwards = false, .exitRange = 2}).waitUntilDone();
        arm.setState(IDLE_DOWN);
        chassis.turnToPoint(-24, 0, {.exitRange = 1}).waitUntilDone();
        chassis.move(50);
        pros::delay(400);
        chassis.move(0);
      } else {
        // touch ladder
        chassis.moveToPoint(-48, 48, {.forwards = false, .exitRange = 1}).waitUntilDone();
        pros::delay(600);
        arm.setState(IDLE_DOWN);
        chassis.moveToPoint(-26, 24, {.forwards = false, .exitRange = 2}).waitUntilDone();
        chassis.turnToHeading(180, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
        chassis.move(50);
        pros::delay(400);
        chassis.move(0);
      }
    } else {
    }
  }
}

void negative_safe_older() {
  // -7 X, -7 Y, 270 deg
  // -1.7 X, -1 Y, -45 deg (1 X, -1.7 Y)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              24 - 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // 1.7 X, -1 Y, 41.6 deg
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              24 - 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  arm.setState(ABOVE_SCORING_ALLIANCE);
  pros::delay(200);
  chassis.moveDistance(7, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_ALLIANCE);
  pros::delay(400);

  chassis.moveDistance(-7, {.forwards = false, .exitRange = 1}).waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.turnToPoint(-24, 24, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-11, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(8);
  toggle_clamp();
  chassis.waitUntilDone();

  // intake ring 2
  chassis.turnToHeading(37, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  pros::delay(100);
  intake.setDirection(FORWARDS);
  chassis
      .moveDistance(21,
                    {
                        .exitRange = 1,
                        .angularCorrection = false,
                    })
      .waitUntilDone();
  chassis.turnToHeading(5, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(13.5, {.exitRange = 1}).waitUntilDone();

  // intake ring 1
  chassis.moveDistance(-16, {.forwards = false, .exitRange = 3}).waitUntilDone();
  chassis.turnToPoint(-24, 48, {.exitRange = 1}).waitUntilDone();
  chassis.moveDistance(16, {.exitRange = 3}).waitUntilDone();
  intake.setDirection(STOPPED);

  intake.setDirection(FORWARDS);
  chassis.moveDistance(-5, {.exitRange = 2}).waitUntilDone();
  chassis.turnToPoint(-54, 54, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-54, 54, {.exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(315, {.exitRange = 1}).waitUntilDone();

  intake.setDirection(REVERSE);
  chassis.move(50);
  pros::delay(700);
  chassis.move(0);
  pros::delay(100);
  intake.setDirection(FORWARDS);
  pros::delay(400);

  if (withAllianceStake) {
    chassis.moveToPoint(-50, 28, {.forwards = false, .exitRange = 1}).waitUntilDone();

    chassis.turnToHeading(180, {.exitRange = 1}).waitUntilDone();
    chassis
        .moveDistance(12, {.voltMin = 30, .exitRange = 2}, twoWheelOdometry.getPose().x,
                      twoWheelOdometry.getPose().y, 180)
        .waitUntilDone();
    chassis.moveDistance(7, {.voltMax = 30, .exitRange = 2}).waitUntilDone();
    pros::delay(400);
    chassis.moveDistance(13, {.voltMax = 60, .exitRange = 2}).waitUntilDone();
    if (matchType == QUALS) {
      chassis.moveToPoint(-48, 2, {.forwards = false, .exitRange = 2}).waitUntilDone();
      chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
      chassis.move(60);
      pros::delay(500);
      chassis.move(0);
    } else {
      // move back from alliance stake
      // chassis.moveToPoint(-48, 12, {.exitRange = 2}).waitUntilDone();
      // pros::delay(1000);
      // arm.setState(IDLE_DOWN);

      // drive to other sides
      // chassis.turnToPoint(-60, -56, {.exitRange = 1}).waitUntilDone();
      // chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
      // chassis.moveToPoint(-60, -56, {.exitRange = 2});
      // chassis.waitUntilDistance(20);
      // intake.setDirection(STOPPED);
      // arm.setState(IDLE_DOWN);
      // chassis.waitUntilDone();
    }
  } else {
    if (matchType == QUALS) {
      if (color == RED) {
        // touch ladder
        chassis.turnToPoint(-24, 24, {.forwards = false, .exitRange = 1}).waitUntilDone();
        pros::delay(400);
        chassis.moveToPoint(-24, 24, {.forwards = false, .exitRange = 2}).waitUntilDone();
        arm.setState(IDLE_DOWN);
        chassis.turnToPoint(-24, 0, {.exitRange = 1}).waitUntilDone();
        chassis.move(50);
        pros::delay(400);
        chassis.move(0);
      } else {
        // touch ladder
        chassis.moveToPoint(-48, 48, {.forwards = false, .exitRange = 1}).waitUntilDone();
        pros::delay(600);
        arm.setState(IDLE_DOWN);
        chassis.moveToPoint(-26, 24, {.forwards = false, .exitRange = 2}).waitUntilDone();
        chassis.turnToHeading(180, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
        chassis.move(50);
        pros::delay(400);
        chassis.move(0);
      }
    } else {
    }
  }
}

void solo_awp() {
  // -7 X, -7 Y, 270 deg
  // -1.7 X, -1 Y, -45 deg (1 X, -1.7 Y)
  if (color == RED) {
    twoWheelOdometry.setPose({-48 - 7 - twoWheelOdometry.getPose().y,
                              24 - 7 + twoWheelOdometry.getPose().x,
                              270 + twoWheelOdometry.getPose().theta},
                             false);
  } else {
    // 1.7 X, -1 Y, 41.6 deg
    twoWheelOdometry.setPose({48 + 7 + twoWheelOdometry.getPose().y,
                              24 - 7 - twoWheelOdometry.getPose().x,
                              90 + twoWheelOdometry.getPose().theta},
                             false);
  }

  arm.setState(ABOVE_SCORING_ALLIANCE);
  pros::delay(200);
  chassis.moveDistance(6.5, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_ALLIANCE);
  pros::delay(400);

  chassis.moveDistance(-6.5, {.forwards = false, .exitRange = 1}).waitUntilDone();
  arm.setState(ABOVE_LOADING);
  chassis.turnToPoint(-24, 24, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-18, {.forwards = false, .voltMin = 40, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-11, {.forwards = false, .voltMax = 40, .exitRange = 1});
  chassis.waitUntilDistance(8);
  toggle_clamp();
  chassis.waitUntilDone();

  // intake ring 2
  chassis.turnToPoint(-15, 40, {.voltMax = 80, .exitRange = 0.5}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-11, 40, {.exitRange = 1}).waitUntilDone();

  // intake ring 1
  intake.setMaxRPM(450);
  chassis.moveDistance(-10, {.forwards = false, .exitRange = 2}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.turnToPoint(-24, 48, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  intake.setMaxRPM(600);
  chassis.moveDistance(20, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);

  // drive towards alliance stake & intake stack
  chassis.turnToPoint(-47, 24, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(-47, 24, {.exitRange = 2}).waitUntilDone();
  toggle_clamp();
  chassis.turnToPoint(-48, 0, {.exitRange = 2}).waitUntilDone();
  intake.setColorSortEnabled(false);
  intake.setMaxRPM(500);
  chassis.moveDistance(12, {.voltMax = 40, .exitRange = 2}).waitUntilDone();
  pros::delay(100);
  chassis.moveDistance(20, {.exitRange = 2}).waitUntilDone();

  // clamp onto other goal
  intake.setDirection(STOPPED);
  intake.setColorSortEnabled(true);
  intake.setMaxRPM(600);
  chassis.turnToPoint(-24, -24, {.forwards = false, .voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(-14, {.forwards = false, .voltMin = 35, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-11, {.forwards = false, .voltMax = 35, .exitRange = 1});
  chassis.waitUntilDistance(8);
  toggle_clamp();
  chassis.waitUntilDone();
  intake.setDirection(FORWARDS);

  // intake ring
  chassis.turnToPoint(-25, -48, {.exitRange = 1}).waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.moveToPoint(-25, -48, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);

  // touch ladder
  chassis.turnToPoint(-25, -14, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  chassis.moveToPoint(-25, -14, {.voltMin = 100, .exitRange = 2}).waitUntilDone();
  chassis.move(30);
  pros::delay(300);
  chassis.move(0);
  intake.setDirection(STOPPED);
}