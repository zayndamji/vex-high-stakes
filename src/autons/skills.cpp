#include "barc/arm.hpp"
#include "barc/intake.hpp"
#include "barc/log.hpp"
#include "barc/util.hpp"
#include "config.hpp"
#include "main.h"
#include "pros/motors.h"

void skills() {
  intake.setUsingVelocity(true);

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
  intake.setUsingVelocity(false);
  arm.setState(LOADING);
  intake.setMaxRPM(450);

  // move back to neutral stake
  chassis.turnToPoint(1.25, -44, {.forwards = false, .exitRange = 2, .turnClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(1.25, -44, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);
  //   leftDistanceOdometry.setEnabled(true);
  pros::delay(200);
  //   leftDistanceOdometry.setEnabled(false);
  intake.setMaxRPM(550);
  arm.setState(ABOVE_LOADING);
  intake.setUsingVelocity(true);

  // score on neutral stake
  chassis.turnToHeading(180, {.voltMax = 70}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
  while (front_distance.get_distance() > 195) {
    int diff = abs(front_distance.get_distance() - 195);

    if (diff > 40) {
      chassis.move(60);
    } else {
      chassis.move(10);
    }

    logMessage(DEBUG, "front distance: %d\n", front_distance.get_distance());

    pros::delay(10);
  }
  intake.setMaxRPM(550);
  chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

  arm.setState(SCORING_NEUTRAL);
  for (int i = 0; i < 2; i++) {
    chassis.move(-40, 40);
    pros::delay(150);
    chassis.move(40, -40);
    pros::delay(150);
  }

  // move back
  chassis
      .moveToPoint(
          0, -48,
          {.forwards = false, .exitRange = 2, .angularCorrection = false, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-46, -47.5, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-46, -47.5, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(-56, -47.5, {.voltMax = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToHeading(135, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveDistance(15, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(65, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  chassis.move(-40);
  pros::delay(400);
  toggle_clamp();
  pros::delay(200);
  intake.setDirection(REVERSE);
  chassis.move(0);
  pros::delay(200);

  // clamp onto mobile goal 3
  chassis.moveToPoint(-48, -27, {.exitRange = 1, .driveClamping = false}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.turnToHeading(180, {.exitRange = 1}).waitUntilDone();
  //   leftDistanceOdometry.setEnabled(true);
  chassis
      .moveDistance(-28, {.forwards = false, .voltMin = 40, .exitRange = 6, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(-48, 24, {.forwards = false, .voltMax = 40, .exitRange = 1})
      .waitUntilDistance(19);
  toggle_clamp();
  chassis.waitUntilDone();
  //   leftDistanceOdometry.setEnabled(false);

  // intake and score ring 14
  chassis.turnToPoint(-30, 25, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(-30, 25, {.exitRange = 3, .driveClamping = false}).waitUntilDone();

  // go to ring on other side
  chassis.moveToPoint(-1, 42, {.voltMin = 127, .exitRange = 8, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(20, 47, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  arm.setState(LOADING);
  intake.setMaxRPM(450);
  intake.setUsingVelocity(false);

  // move back to neutral stake
  chassis.turnToPoint(-1, 45, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-1, 45, {.forwards = false, .exitRange = 2}).waitUntilDone();
  chassis.turnToHeading(90, {.exitRange = 1}).waitUntilDone();
  intake.setDirection(STOPPED);
  //   rightDistanceOdometry.setEnabled(true);
  pros::delay(200);
  //   rightDistanceOdometry.setEnabled(false);
  intake.setMaxRPM(550);
  arm.setState(ABOVE_LOADING);
  intake.setUsingVelocity(true);

  // score on neutral stake
  chassis.turnToHeading(0, {.voltMax = 70}).waitUntilDone();
  intake.setDirection(FORWARDS);
  while (front_distance.get_distance() > 200) {
    int diff = abs(front_distance.get_distance() - 200);

    if (diff > 40) {
      chassis.move(60);
    } else {
      chassis.move(10);
    }

    logMessage(DEBUG, "front distance: %d\n", front_distance.get_distance());

    pros::delay(10);
  }

  intake.setMaxRPM(550);
  arm.setState(SCORING_NEUTRAL);
  for (int i = 0; i < 2; i++) {
    chassis.move(-40, 40);
    pros::delay(150);
    chassis.move(40, -40);
    pros::delay(150);
  }

  // move back
  chassis
      .moveToPoint(
          0, 46.5,
          {.forwards = false, .exitRange = 2, .angularCorrection = false, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-46, 46.5, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-46, 46.5, {.exitRange = 4, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(-56, 46.5, {.voltMax = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis.turnToHeading(45, {.exitRange = 1, .turnClamping = false}).waitUntilDone();
  chassis.moveDistance(15, {.exitRange = 1, .driveClamping = false}).waitUntilDone();

  chassis.turnToHeading(115, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  chassis.move(-40);
  pros::delay(400);
  toggle_clamp();
  pros::delay(200);
  intake.setDirection(REVERSE);
  chassis.move(0);
  pros::delay(200);

  // go to other side
  chassis.moveToPoint(-1, 40, {.voltMin = 127, .exitRange = 4, .driveClamping = false})
      .waitUntilDone();
  intake.setDirection(FORWARDS);
  intake.setMaxRPM(450);
  intake.setUsingVelocity(false);
  arm.setState(LOADING);
  chassis.moveToPoint(24, 24, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(47, 0, {.forwards = false, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(47, 0, {.forwards = false, .voltMax = 50, .exitRange = 2.5})
      .waitUntilDistance(10);
  intake.setDirection(STOPPED);
  chassis.waitUntilDistance(25);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToHeading(90).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setUsingVelocity(true);
  arm.setState(barc::ABOVE_SCORING_ALLIANCE);
  chassis
      .moveDistance((front_distance.get_distance() - 380) / 25.4,
                    {.voltMax = 60, .voltMin = 10, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
  printf("disastasnce: %d\n", front_distance.get_distance());

  while (front_distance.get_distance() > 360) {
    int diff = abs(front_distance.get_distance() - 360);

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
  //   twoWheelOdometry.setPose({66.622f - mmToIn(front_distance.get_distance()),
  //                             twoWheelOdometry.getPose().y, twoWheelOdometry.getPose().theta},
  //                            false);
  printf("{%f, %f, %f}\n", twoWheelOdometry.getPose().x, twoWheelOdometry.getPose().y,
         twoWheelOdometry.getPose().theta);

  chassis.move(0);
  arm.setState(SCORING_ALLIANCE);

  pros::delay(150);
  // wiggle
  for (int i = 0; i < 2; i++) {
    chassis.move(40, -40);
    pros::delay(150);
    chassis.move(-40, 40);
    pros::delay(150);
  }

  chassis.moveDistance(-14, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(48, 44, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(48, 44, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.moveDistance(-10, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();

  chassis.turnToPoint(56, 48, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(56, 48, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(34, 30, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  pros::delay(100);

  chassis.turnToHeading(225, {.exitRange = 1}).waitUntilDone();
  pros::delay(100);
  intake.setDirection(STOPPED);
  chassis.moveToPoint(3, 3, {.exitRange = 2, .driveClamping = false});
  chassis.waitUntilDistance(23);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  intake.setDirection(STOPPED);

  chassis.turnToPoint(23, -23, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  chassis.moveToPoint(23, -23, {.voltMin = 127, .exitRange = 5, .driveClamping = false})
      .waitUntilDistance(21);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  chassis.moveToPoint(46, -46, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.moveToPoint(36, -54, {.forwards = false, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();

  chassis.turnToPoint(45, -60, {.exitRange = 2, .turnClamping = false}).waitUntilDone();
  toggle_doinker();
  chassis.moveToPoint(45, -60, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  chassis.move(60, -60);
  pros::delay(200);

  // doinker out corner
  chassis.move(70);
  pros::delay(500);
  chassis.turnToHeading(0, {.voltMin = 127, .exitRange = 10, .turnClamping = false, .timeout = 500})
      .waitUntilDone();

  chassis.turnToHeading(295, {.exitRange = 4, .turnClamping = false}).waitUntilDone();
  toggle_doinker();
  toggle_clamp();
  pros::delay(200);
  chassis.move(-40);
  pros::delay(400);
  toggle_clamp();
  pros::delay(200);
  intake.setDirection(REVERSE);
  chassis.move(0);
  pros::delay(200);

  chassis.moveDistance(12, {.exitRange = 2, .driveClamping = false}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(60, -3, {.exitRange = 2, .driveClamping = false}).waitUntilDone();

  chassis.turnToPoint(64, 60, {.forwards = false, .exitRange = 2, .turnClamping = false})
      .waitUntilDone();
  chassis
      .moveDistance(-6, {.forwards = false, .voltMin = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  chassis
      .moveDistance(-11, {.forwards = false, .voltMax = 40, .exitRange = 2, .driveClamping = false})
      .waitUntilDistance(8);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToHeading(20, {.exitRange = 1, .timeout = 2000}).waitUntilDone();
  toggle_doinker();
  chassis.move(80);
  pros::delay(700);
  chassis
      .turnToHeading(270, {.voltMin = 127, .exitRange = 10, .turnClamping = false, .timeout = 500})
      .waitUntilDone();

  chassis.turnToHeading(225, {.exitRange = 1, .turnClamping = false, .timeout = 600})
      .waitUntilDone();
  toggle_doinker();
  toggle_clamp();
  pros::delay(100);
  chassis.move(-40);
  pros::delay(400);
  toggle_clamp();
  pros::delay(200);
  intake.setDirection(REVERSE);
  chassis.move(0);
  pros::delay(200);

  chassis.moveDistance(7, {.voltMax = 40, .voltMin = 40, .exitRange = 1, .driveClamping = false})
      .waitUntilDone();
  chassis.moveToPoint(37, 33, {.voltMax = 90, .exitRange = 2, .driveClamping = false})
      .waitUntilDone();
  pros::delay(100);
  intake.setDirection(REVERSE);
  arm.setState(SCORING_NEUTRAL);
  chassis.turnToHeading(45, {.exitRange = 1}).waitUntilDone();
  pros::delay(100);

  return;

  intake.setDirection(STOPPED);
  chassis.move(-127);
  pros::delay(400);
  chassis.move(-60);
  while (fabs(imu.get_roll()) < 16) {
    pros::delay(10);
  }
  arm.setState(barc::IDLE_DOWN);
  pros::delay(200);
  chassis.move(127);
  pros::delay(150);
  chassis.move(0);
}