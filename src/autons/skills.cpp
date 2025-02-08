#include "barc/arm.hpp"
#include "barc/intake.hpp"
#include "barc/log.hpp"
#include "barc/util.hpp"
#include "config.hpp"
#include "main.h"
#include "pros/motors.h"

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
  chassis.moveToPoint(-50, 0, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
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
  chassis.moveToPoint(-27, -24, {.exitRange = 3, .driveClamping = false}).waitUntilDone();

  // go to ring on other side
  chassis.moveToPoint(-1, -40, {.voltMin = 127, .exitRange = 8, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(20, -45, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  // intake second ring on other side
  chassis.moveToPoint(43.5, -46, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  // intake.setMaxRPM(600);
  arm.setState(LOADING);

  // move back to neutral stake
  leftDistanceOdometry.setEnabled(true);
  chassis.turnToPoint(2, -40, {.forwards = false, .exitRange = 2, .turnClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(2, -40, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
  arm.setState(IDLE_UP);

  // score on neutral stake
  chassis.turnToHeading(180, {.voltMax = 70}).waitUntilDone();
  leftDistanceOdometry.setEnabled(false);
  intake.setDirection(FORWARDS);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  while (front_distance.get_distance() > 195) {
    int diff = abs(front_distance.get_distance() - 195);

    if (diff > 40) {
      chassis.move(60);
    } else {
      intake.setMaxRPM(150);
      chassis.move(10);
    }

    logMessage(DEBUG, "front distance: %d\n", front_distance.get_distance());

    pros::delay(10);
  }
  intake.setDirection(STOPPED);
  intake.setMaxRPM(550);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

  arm.setState(SCORING_NEUTRAL);
  for (int i = 0; i < 2; i++) {
    chassis.move(-40, 40);
    pros::delay(150);
    chassis.move(40, -40);
    pros::delay(150);
  }
  chassis.moveDistance(-10, {.forwards = false, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
  arm.setState(LOADING);
  pros::delay(300);
  intake.setDirection(FORWARDS);
  intake.setMaxRPM(500);
  pros::delay(450);
  intake.setMaxRPM(550);

  arm.setState(IDLE_UP);
  chassis.moveDistance(10, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_NEUTRAL);
  pros::delay(100);
  //   for (int i = 0; i < 2; i++) {
  //     chassis.move(-30, 30);
  //     pros::delay(150);
  //     chassis.move(30, -30);
  //     pros::delay(150);
  //   }

  // move back
  chassis
      .moveToPoint(
          0, -49,
          {.forwards = false, .exitRange = 2, .angularCorrection = false, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-46, -46.5, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-46, -46.5, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(-56, -46.5, {.voltMax = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToHeading(135, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveDistance(15, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(65, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  chassis.move(-70);
  pros::delay(300);
  toggle_clamp();
  pros::delay(200);
  intake.setDirection(REVERSE);

  // clamp onto mobile goal 3
  chassis.moveToPoint(-48, -24, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
  intake.setDirection(FORWARDS);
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

  // intake and score ring 14
  chassis.turnToPoint(-30, 24, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-30, 24, {.exitRange = 3, .driveClamping = false}).waitUntilDone();

  // go to ring on other side
  chassis.moveToPoint(-1, 41.5, {.voltMin = 127, .exitRange = 8, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(20, 45, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  // intake second ring on other side
  chassis.moveToPoint(43.5, 46, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  // intake.setMaxRPM(600);
  arm.setState(LOADING);

  // move back to neutral stake
  chassis.turnToPoint(0, 41, {.forwards = false, .exitRange = 1}).waitUntilDone();
  rightDistanceOdometry.setEnabled(true);
  chassis.moveToPoint(0, 41, {.forwards = false, .exitRange = 2}).waitUntilDone();
  arm.setState(IDLE_UP);
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();

  // score on neutral stake
  chassis.turnToHeading(0, {.voltMax = 70}).waitUntilDone();
  rightDistanceOdometry.setEnabled(false);
  intake.setDirection(FORWARDS);
  while (front_distance.get_distance() > 200) {
    int diff = abs(front_distance.get_distance() - 200);

    if (diff > 40) {
      chassis.move(60);
    } else {
      intake.setMaxRPM(150);
      chassis.move(10);
    }

    logMessage(DEBUG, "front distance: %d\n", front_distance.get_distance());

    pros::delay(10);
  }

  intake.setDirection(STOPPED);
  intake.setMaxRPM(550);
  arm.setState(SCORING_NEUTRAL);
  for (int i = 0; i < 2; i++) {
    chassis.move(-40, 40);
    pros::delay(150);
    chassis.move(40, -40);
    pros::delay(150);
  }
  chassis.moveDistance(-10, {.forwards = false, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
  arm.setState(LOADING);
  pros::delay(300);
  intake.setDirection(FORWARDS);
  intake.setMaxRPM(500);
  pros::delay(400);
  intake.setMaxRPM(550);

  arm.setState(IDLE_UP);
  chassis.moveDistance(10, {.exitRange = 1, .angularCorrection = false}).waitUntilDone();
  arm.setState(SCORING_NEUTRAL);
  pros::delay(250);
  //   for (int i = 0; i < 2; i++) {
  //     chassis.move(-30, 30);
  //     pros::delay(150);
  //     chassis.move(30, -30);
  //     pros::delay(150);
  //   }

  // move back
  chassis
      .moveToPoint(
          0, 47,
          {.forwards = false, .exitRange = 2, .angularCorrection = false, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-46, 47, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-46, 47, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(-56, 47, {.voltMax = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToHeading(45, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveDistance(15, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(115, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  chassis.move(-90);
  pros::delay(300);
  toggle_clamp();
  pros::delay(200);
  intake.setDirection(REVERSE);

  // go to other side
  chassis.moveToPoint(-1, 40, {.voltMin = 127, .exitRange = 4, .driveClamping = false})
      .waitUntilDone();
  intake.setDirection(FORWARDS);
  arm.setState(LOADING);
  chassis.moveToPoint(24, 24, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(47.5, 0.5, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(47.5, 0.5, {.forwards = false, .voltMax = 50, .exitRange = 2})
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

  while (front_distance.get_distance() > 350) {
    int diff = abs(front_distance.get_distance() - 350);

    if (diff > 60) {
      chassis.move(60);
    } else {
      chassis.move(40);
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
  for (int i = 0; i < 3; i++) {
    chassis.move(-40, 40);
    pros::delay(150);
    chassis.move(40, -40);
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

  chassis.turnToPoint(2, 2, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(2, 2, {.exitRange = 2, .driveClamping = false});
  chassis.waitUntilDistance(30);
  intake.setDirection(STOPPED);
  chassis.waitUntilDistance(61);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  intake.setDirection(STOPPED);

  chassis.turnToPoint(23, -23, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(23, -23, {.voltMin = 127, .exitRange = 5, .driveClamping = false})
      .waitUntilDistance(20);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  chassis.moveToPoint(60, -47, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(48, -56, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(48, -56, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  //   // new code
  //   toggle_doinker();
  //   chassis.turnToHeading(110, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  //   chassis.move(127);
  //   pros::delay(300);
  //   chassis.turnToHeading(0, {.voltMin = 127, .exitRange = 10, .turnClamping = false})
  //       .waitUntilDone();

  chassis.turnToHeading(295, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  //   toggle_doinker(); // new code
  toggle_clamp();
  pros::delay(200);
  chassis.move(-127);
  pros::delay(300);
  intake.setDirection(REVERSE);
  pros::delay(200);

  chassis.moveDistance(5, {.voltMax = 40, .exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.moveDistance(16, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
  chassis.turnToPoint(57, 12, {.forwards = false, .exitRange = 2, .turnClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(57, 12, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();

  // chassis.turnToPoint(59, 60, {.forwards = false, .exitRange = 2, .turnClamping = false})
  //     .waitUntilDone();
  // chassis
  //     .moveDistance(-6, {.forwards = false, .voltMax = 40, .exitRange = 3, .driveClamping =
  //     false}) .waitUntilDone();
  // toggle_clamp();

  chassis.turnToPoint(62, 57, {.forwards = false, .exitRange = 2, .turnClamping = false})
      .waitUntilDone();
  chassis
      .moveDistance(-8, {.forwards = false, .voltMax = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDistance(5);
  toggle_clamp();
  chassis.waitUntilDone();
  chassis
      .moveToPoint(62, 57,
                   {.forwards = false, .exitRange = 1, .driveClamping = false, .timeout = 1500})
      .waitUntilDone();

  chassis.turnToHeading(225, {.exitRange = 1, .turnClamping = false, .timeout = 400})
      .waitUntilDone();
  toggle_clamp();
  chassis.move(-127);
  pros::delay(500);
  chassis.move(0);

  chassis.moveDistance(7, {.voltMax = 40, .voltMin = 40, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(33, 33, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  intake.setDirection(STOPPED);
  arm.setState(IDLE_UP);
  chassis.turnToHeading(45, {.exitRange = 1}).waitUntilDone();
  pros::delay(100);

  chassis.move(-127);
  pros::delay(450);
  chassis.move(-50);
  pros::delay(300);
  arm.setState(IDLE_DOWN);
  chassis.move(127);
  pros::delay(200);
  chassis.move(0);
}