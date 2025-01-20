#include "barc/intake.hpp"
#include "barc/util.hpp"
#include "config.hpp"
#include "main.h"

void skills() {
  // -41, 0, 90 (initial setup)
  // -61.5, 0, 90 (displayed as 0, -20.5, 0 on brain, final position)
  color = RED;
  twoWheelOdometry.setPose({-61.5, 0, 90}, false);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

  // score preload on red alliance stake
  intake.setDirection(FORWARDS);
  pros::delay(400);

  // move towards mobile goal 4
  chassis.moveToPoint(-48, 0, {.exitRange = 3, .driveClamping = false}).waitUntilDone();
  chassis.turnToHeading(0, {.exitRange = 1, .turnClamping = false}).waitUntilDone();

  // clamp onto mobile goal 4
  chassis
      .moveDistance(-11, {.forwards = false, .voltMin = 50, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis
      .moveDistance(-9, {.forwards = false, .voltMax = 50, .exitRange = 1, .driveClamping = false})
      .waitUntilDistance(6);
  toggle_clamp(true);
  chassis.waitUntilDone();

  // intake and score ring 14
  chassis.turnToPoint(-27, -24, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-27, -24, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  // go to ring on other side
  chassis.moveToPoint(-1, -41, {.voltMin = 127, .exitRange = 6, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(20, -45, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  // intake second ring on other side
  chassis.moveToPoint(44, -46, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  arm.setState(LOADING);

  // move back to neutral stake
  leftDistanceOdometry.setEnabled(true);
  chassis.turnToPoint(0.5, -40, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(0.5, -40, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
  leftDistanceOdometry.setEnabled(false);
  arm.setState(IDLE_UP);

  // score on neutral stake
  chassis.turnToHeading(180, {.voltMax = 70}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveDistance(19, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  intake.setDirection(STOPPED);
  arm.setState(SCORING_NEUTRAL);
  for (int i = 0; i < 3; i++) {
    chassis.move(-30, 30);
    pros::delay(150);
    chassis.move(30, -30);
    pros::delay(150);
  }
  chassis.moveDistance(-12, {.forwards = false, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
  arm.setState(LOADING);
  pros::delay(700);

  intake.setDirection(FORWARDS);
  pros::delay(400);
  arm.setState(IDLE_UP);
  chassis.moveDistance(12, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_NEUTRAL);
  pros::delay(100);
  for (int i = 0; i < 2; i++) {
    chassis.move(-30, 30);
    pros::delay(150);
    chassis.move(30, -30);
    pros::delay(150);
  }

  // move back
  chassis
      .moveToPoint(
          0, -48,
          {.forwards = false, .exitRange = 4, .angularCorrection = false, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-56, -47, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-56, -47, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.turnToHeading(135, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveDistance(15, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(65, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  toggle_clamp();
  chassis.move(-50);
  pros::delay(500);
  intake.setDirection(STOPPED);

  // clamp onto mobile goal 3
  chassis.moveToPoint(-48, -24, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
  chassis.turnToHeading(180, {.exitRange = 1}).waitUntilDone();
  leftDistanceOdometry.setEnabled(true);
  chassis
      .moveDistance(-30, {.forwards = false, .voltMin = 50, .exitRange = 5, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(-48, 24, {.forwards = false, .voltMax = 50, .exitRange = 1})
      .waitUntilDistance(13);
  toggle_clamp();
  chassis.waitUntilDone();
  leftDistanceOdometry.setEnabled(false);

  // intake rings and go to other side
  intake.setDirection(FORWARDS);
  chassis.turnToPoint(-24, 24, {.exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-24, 24, {.exitRange = 2}).waitUntilDone();
  chassis.moveToPoint(-1, 41, {.voltMin = 127, .exitRange = 6, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(20, 45, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  // intake second ring on other side
  chassis.moveToPoint(44, 46, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  arm.setState(LOADING);

  // move back to neutral stake
  chassis.turnToPoint(1, 40, {.forwards = false, .exitRange = 1}).waitUntilDone();
  rightDistanceOdometry.setEnabled(true);
  chassis.moveToPoint(1, 40, {.forwards = false, .exitRange = 2}).waitUntilDone();
  arm.setState(IDLE_UP);
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
  rightDistanceOdometry.setEnabled(false);

  // score on neutral stake
  chassis.turnToHeading(0, {.voltMax = 80}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveDistance(19, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  intake.setDirection(STOPPED);
  arm.setState(SCORING_NEUTRAL);
  for (int i = 0; i < 3; i++) {
    chassis.move(-30, 30);
    pros::delay(150);
    chassis.move(30, -30);
    pros::delay(150);
  }
  chassis.moveDistance(-12, {.forwards = false, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
  arm.setState(LOADING);
  pros::delay(500);

  intake.setDirection(FORWARDS);
  pros::delay(400);
  arm.setState(IDLE_UP);
  chassis.moveDistance(12, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_NEUTRAL);
  pros::delay(100);
  for (int i = 0; i < 2; i++) {
    chassis.move(-40, 40);
    pros::delay(150);
    chassis.move(40, -40);
    pros::delay(150);
  }

  // move back
  chassis
      .moveToPoint(
          0, 48,
          {.forwards = false, .exitRange = 4, .angularCorrection = false, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  intake.setDirection(FORWARDS);

  chassis.turnToPoint(-56, 48, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(-56, 48, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.turnToHeading(45, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveDistance(14, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(115, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  toggle_clamp();
  chassis
      .moveDistance(-12,
                    {.forwards = false, .exitRange = 3, .driveClamping = false, .timeout = 1000})
      .waitUntilDone();
  intake.setDirection(STOPPED);

  // go to other side
  chassis.moveToPoint(-1, 40, {.voltMin = 127, .exitRange = 4, .driveClamping = false})
      .waitUntilDone();
  intake.setDirection(FORWARDS);
  arm.setState(LOADING);
  chassis.moveToPoint(24, 24, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(46.5, 1.5, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(46.5, 1.5, {.forwards = false, .voltMax = 50, .exitRange = 1})
      .waitUntilDistance(25);
  toggle_clamp();
  chassis.waitUntilDone();

  arm.setState(ABOVE_SCORING_ALLIANCE);
  chassis.turnToHeading(90).waitUntilDone();
  chassis
      .moveDistance((front_distance.get_distance() - 370) / 25.4,
                    {.voltMax = 60, .voltMin = 10, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
  printf("disastasnce: %d\n", front_distance.get_distance());

  while (front_distance.get_distance() > 330) {
    int diff = abs(front_distance.get_distance() - 330);

    if (diff > 50) {
      chassis.move(40);
    } else {
      chassis.move(20);
    }

    printf("disastasnce: %d\n", front_distance.get_distance());

    pros::delay(10);
  }
  printf("disastasnce: %d\n", front_distance.get_distance());

  printf("{%f, %f, %f}\n", twoWheelOdometry.getPose().x, twoWheelOdometry.getPose().y,
         twoWheelOdometry.getPose().theta);
  twoWheelOdometry.setPose({66.622f - mmToIn(front_distance.get_distance()),
                            twoWheelOdometry.getPose().y, twoWheelOdometry.getPose().theta},
                           false);
  printf("{%f, %f, %f}\n", twoWheelOdometry.getPose().x, twoWheelOdometry.getPose().y,
         twoWheelOdometry.getPose().theta);

  chassis.move(0);
  arm.setState(SCORING_ALLIANCE);

  // wiggle
  for (int i = 0; i < 5; i++) {
    chassis.move(-30, 30);
    pros::delay(150);
    chassis.move(30, -30);
    pros::delay(150);
  }

  chassis.moveDistance(-14, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(46, 56, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(46, 56, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.turnToPoint(56, 48, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(56, 48, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(0, 0, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(0, 0, {.exitRange = 2, .driveClamping = false});
  chassis.waitUntilDistance(30);
  intake.setDirection(STOPPED);
  chassis.waitUntilDistance(69);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();

  intake.setDirection(STOPPED);
  chassis.turnToPoint(24, -24, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(24, -24, {.voltMin = 127, .exitRange = 5, .driveClamping = false})
      .waitUntilDistance(18);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  chassis.moveToPoint(54, -48, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(48, -54, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(48, -54, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(295, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  toggle_clamp();
  chassis.move(-50);
  pros::delay(500);

  chassis.moveDistance(30, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
  chassis.turnToPoint(56, 42, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(56, 42, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  intake.setDirection(REVERSE);

  chassis.turnToPoint(60, 60, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.move(60);
  pros::delay(800);
  chassis.move(0);

  chassis.moveDistance(-16, {.forwards = false, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
}