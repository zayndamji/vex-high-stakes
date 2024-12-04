#include "main.h"

using namespace barc;

void skills() {
  // setup auton
  twoWheelOdometry.setPose({-57, 0, 90}, false);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

  // score preload on red alliance stake
  chassis.moveToPoint(-63, 0, {.forwards = false, .voltMax = 40, .voltMin = 5, .exitRange = 1})
      .waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.move(0);
  pros::delay(400);

  // move towards mobile goal 4
  chassis.moveToPoint(-48, 0, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.turnToPoint(-48, -22, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();

  // clamp onto mobile goal 4
  chassis.moveToPoint(-48, -22, {.forwards = false, .voltMax = 50, .voltMin = 5, .exitRange = 1})
      .waitUntilDistance(17);
  toggle_clamp(true);
  chassis.waitUntilDone();
  intake.setDirection(FORWARDS);

  // intake and score rings 14, 19
  chassis.turnToPoint(-27, -24, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-27, -24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(0, -40, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(0, -40, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(21, -45, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(21, -45, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);

  // intake ring 23
  chassis.turnToPoint(1, -58, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(1, -58, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  arm.setState(LOADING);
  chassis.turnToHeading(180, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(700);
  intake.setDirection(STOPPED);

  // score ring 23 on neutral stake
  chassis.move(80);
  intake.setDirection(REVERSE);
  pros::delay(60);
  intake.setDirection(STOPPED);
  arm.setState(SCORING_NEUTRAL);
  pros::delay(800);
  chassis.move(0);
  pros::delay(100);
  chassis.moveToPoint(0, -50, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1});
  pros::delay(200);
  arm.setState(IDLE_DOWN);
  chassis.waitUntilDone();
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(0, -57, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(0, -47, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(0, -47, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();

  // score rings 18, 17, 16, 22
  chassis.turnToPoint(-24, -47, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, -47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-45, -47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(400);
  chassis.moveToPoint(-58, -47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-46, -58, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-46, -58, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();

  // place goal in corner
  chassis.turnToHeading(70, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(800);
  chassis.move(-90);
  toggle_clamp();
  pros::delay(300);
  chassis.move(0);

  // clamp onto mobile goal 3
  chassis.turnToPoint(-48, -48, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-48, -48, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-48, 6, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(-48, 6, {.forwards = false, .voltMax = 127, .voltMin = 40, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(-48, 25, {.forwards = false, .voltMax = 40, .voltMin = 10, .exitRange = 1})
      .waitUntilDistance(14);
  toggle_clamp();
  chassis.waitUntilDone();

  // intake rings 11, 13
  chassis.turnToPoint(-24, 24, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(600);
  intake.setDirection(STOPPED);
  chassis.turnToPoint(-3, 3, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-3, 3, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(2, -2, {.voltMax = 40, .voltMin = 5, .exitRange = 1}).waitUntilDone();
  pros::delay(600);
  intake.setDirection(STOPPED);
  chassis.moveToPoint(-22, 22, {.forwards = false, .voltMax = 127, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();

  // intake rings 7, 5, 6, 2
  intake.setDirection(FORWARDS);
  chassis.turnToPoint(-23, 47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-23, 47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(-44, 47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-44, 47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(400);
  chassis.moveToPoint(-58, 47, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(300);
  chassis.turnToPoint(-46, 58, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-46, 58, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();

  // place goal in corner
  chassis.turnToHeading(115, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(500);
  toggle_clamp();
  pros::delay(200);
  chassis.move(-80);
  pros::delay(700);
  chassis.move(80);
  pros::delay(200);

  // intake ring 3
  chassis.turnToPoint(-1, 56, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-1, 56, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  arm.setState(LOADING);
  chassis.turnToHeading(0, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(700);
  intake.setDirection(STOPPED);

  // score ring 3 on neutral stake
  chassis.move(80);
  intake.setDirection(REVERSE);
  pros::delay(60);
  intake.setDirection(STOPPED);
  arm.setState(SCORING_NEUTRAL);
  pros::delay(800);
  chassis.move(0);
  pros::delay(100);
  chassis.moveToPoint(0, 48, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1});
  pros::delay(200);
  arm.setState(IDLE_DOWN);
  chassis.waitUntilDone();
  intake.setDirection(FORWARDS);

  // move to other side
  chassis.turnToPoint(0, 48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(0, 48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();

  // intake ring 12
  chassis.turnToPoint(24, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(24, 24, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  pros::delay(200);
  intake.setDirection(STOPPED);

  // clamp onto mobile goal 3
  chassis.turnToPoint(40, 8, {.forwards = false, .voltMax = 127, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(40, 8, {.forwards = false, .voltMax = 127, .voltMin = 40, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(49, -1, {.forwards = false, .voltMax = 40, .voltMin = 10, .exitRange = 1})
      .waitUntilDistance(9);
  toggle_clamp();
  chassis.waitUntilDone();
  intake.setDirection(FORWARDS);

  // score rings 9, 10, 8
  chassis.turnToPoint(44, 24, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(44, 24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(48, 48, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(48, 48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(48, 36, {.forwards = false, .voltMax = 127, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.turnToPoint(60, 46, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(60, 46, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(48, 36, {.forwards = false, .voltMax = 127, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.turnToPoint(24, 48, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(24, 48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();

  // score rings 15, 20
  chassis.turnToPoint(46, 0, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(46, 0, {.forwards = false, .voltMax = 127, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.turnToPoint(24, -24, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(24, -24, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(24, -48, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(24, -48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(34, -48, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(34, -48, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.turnToPoint(48, -58, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  toggle_doinker();
  chassis.moveToPoint(48, -58, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();

  // place goal in corner
  chassis.move(50);
  pros::delay(600);
  chassis.turnToHeading(0, {.voltMax = 127, .voltMin = 80, .exitRange = 5}).waitUntilDone();
  chassis.turnToHeading(315, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  toggle_doinker();
  toggle_clamp();
  pros::delay(200);
  chassis.move(-80);
  pros::delay(600);
  chassis.move(0);

  // score ring on blue alliance stake
  chassis.moveToPoint(40, 1, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToPoint(56, 1, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(56, 1, {.forwards = false, .voltMax = 60, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.turnToHeading(270, {.voltMax = 60, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(65.5, 1, {.forwards = false, .voltMax = 40, .voltMin = 5, .exitRange = 1})
      .waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.move(0);
  pros::delay(400);

  // clamp onto mobile goal 2
  chassis.moveToPoint(46, 0, {.voltMax = 80, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);
  chassis.turnToPoint(60, 28, {.forwards = false, .voltMax = 80, .voltMin = 10, .exitRange = 1})
      .waitUntilDone();
  chassis.moveToPoint(60, 28, {.forwards = false, .voltMax = 50, .voltMin = 10, .exitRange = 1})
      .waitUntilDistance(28);
  toggle_clamp();
  chassis.waitUntilDone();

  // place goal in corner
  chassis.turnToHeading(30, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  toggle_doinker();
  chassis.moveToPoint(64, 57, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(270, {.voltMax = 127, .voltMin = 127, .exitRange = 5}).waitUntilDone();
  chassis.turnToHeading(225, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  toggle_clamp();
  pros::delay(100);
  chassis.move(-100);
  pros::delay(600);
  chassis.move(50);
  pros::delay(200);
  chassis.move(0);

  // turn on climb
  intake.setDirection(REVERSE);
  pros::delay(40);
  intake.setDirection(STOPPED);
  arm.setState(SCORING_NEUTRAL);

  // climb
  chassis.moveToPoint(28, 28, {.voltMax = 127, .voltMin = 10, .exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(45, {.voltMax = 127, .voltMin = 10, .exitRange = 5}).waitUntilDone();
  toggle_odom_lift(true);
  chassis.move(-60);
  pros::delay(1000);
  chassis.move(10);
  pros::delay(200);
  chassis.move(0);
}