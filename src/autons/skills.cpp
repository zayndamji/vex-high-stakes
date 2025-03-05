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
  chassis.moveToPoint(-50, 0, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.turnToHeading(0, {.voltMax = 80, .exitRange = 1}).waitUntilDone();

  // clamp onto mobile goal 4
  chassis.moveDistance(-11, {.forwards = false, .voltMax = 80, .voltMin = 50, .exitRange = 2})
      .waitUntilDone();
  chassis.moveDistance(-9, {.forwards = false, .voltMax = 50, .exitRange = 1}).waitUntilDistance(6);
  toggle_clamp(true);
  chassis.waitUntilDone();

  // intake and score ring 14
  chassis.turnToPoint(-27, -24, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-27, -24, {.voltMax = 80, .exitRange = 3}).waitUntilDone();

  // go to ring on other side
  chassis.moveToPoint(-1, -40, {.voltMin = 80, .exitRange = 8}).waitUntilDone();
  chassis.moveToPoint(20, -45, {.voltMax = 80, .exitRange = 2}).waitUntilDone();

  // move back
  chassis
      .moveToPoint(0, -48,
                   {.forwards = false, .voltMax = 80, .exitRange = 2, .angularCorrection = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-46, -47.5, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-46, -47.5, {.voltMax = 80, .exitRange = 4}).waitUntilDone();
  chassis.moveToPoint(-56, -47.5, {.voltMax = 40, .exitRange = 2}).waitUntilDone();
  chassis.turnToHeading(135, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(15, {.voltMax = 80, .exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(65, {.voltMax = 80, .exitRange = 4}).waitUntilDone();
  chassis.move(-60);
  pros::delay(300);
  toggle_clamp();
  pros::delay(300);
  intake.setDirection(REVERSE);

  // clamp onto mobile goal 3
  chassis.moveToPoint(-48, -27, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.turnToHeading(180, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  leftDistanceOdometry.setEnabled(true);
  chassis.moveDistance(-28, {.forwards = false, .voltMax = 80, .voltMin = 40, .exitRange = 6})
      .waitUntilDone();
  chassis.moveToPoint(-48, 24, {.forwards = false, .voltMax = 40, .exitRange = 1})
      .waitUntilDistance(19);
  toggle_clamp();
  chassis.waitUntilDone();
  leftDistanceOdometry.setEnabled(false);

  // intake and score ring 14
  chassis.turnToPoint(-30, 25, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(-30, 25, {.voltMax = 80, .exitRange = 3}).waitUntilDone();

  // go to ring on other side
  chassis.moveToPoint(-1, 42, {.voltMin = 127, .exitRange = 8}).waitUntilDone();
  chassis.moveToPoint(20, 47, {.voltMax = 80, .exitRange = 2}).waitUntilDone();

  // move back
  chassis
      .moveToPoint(0, 46.5,
                   {.forwards = false, .voltMax = 80, .exitRange = 2, .angularCorrection = false})
      .waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(-46, 46.5, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  intake.setMaxRPM(550);
  intake.setDirection(FORWARDS);

  chassis.moveToPoint(-46, 46.5, {.voltMax = 80, .exitRange = 4}).waitUntilDone();
  chassis.moveToPoint(-56, 46.5, {.voltMax = 40, .exitRange = 2}).waitUntilDone();
  chassis.turnToHeading(45, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.moveDistance(15, {.voltMax = 80, .exitRange = 1}).waitUntilDone();

  chassis.turnToHeading(115, {.voltMax = 80, .exitRange = 4}).waitUntilDone();
  chassis.move(-60);
  pros::delay(300);
  toggle_clamp();
  pros::delay(300);
  intake.setDirection(REVERSE);

  // go to other side
  chassis.moveToPoint(-1, 40, {.voltMin = 70, .exitRange = 4}).waitUntilDone();
  intake.setDirection(FORWARDS);
  intake.setMaxRPM(450);
  intake.setUsingVelocity(false);
  arm.setState(LOADING);
  chassis.moveToPoint(24, 24, {.voltMax = 80, .exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(48, 0, {.forwards = false, .voltMax = 80, .exitRange = 1}).waitUntilDone();
  chassis.moveToPoint(48, 0, {.forwards = false, .voltMax = 50, .exitRange = 2.5})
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
      .moveDistance(6, {.voltMax = 60, .voltMin = 10, .exitRange = 1, .angularCorrection = false})
      .waitUntilDone();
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

  chassis.moveDistance(-14, {.forwards = false, .voltMax = 80, .exitRange = 2}).waitUntilDone();
  arm.setState(IDLE_DOWN);
  chassis.turnToPoint(46, 44, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(46, 44, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-10, {.forwards = false, .voltMax = 80, .exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(56, 46, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.moveToPoint(56, 46, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.moveToPoint(34, 30, {.forwards = false, .voltMax = 80, .exitRange = 2}).waitUntilDone();
  pros::delay(100);

  chassis.turnToHeading(225, {.voltMax = 80, .exitRange = 1}).waitUntilDone();
  pros::delay(100);
  intake.setDirection(STOPPED);
  chassis.moveToPoint(3, 3, {.voltMax = 80, .exitRange = 2});
  chassis.waitUntilDistance(23);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  intake.setDirection(STOPPED);

  chassis.turnToPoint(23, -23, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.moveToPoint(23, -23, {.voltMin = 127, .exitRange = 5}).waitUntilDistance(21);
  intake.setDirection(FORWARDS);
  chassis.waitUntilDone();
  chassis.moveToPoint(46, -46, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.moveToPoint(36, -54, {.forwards = false, .voltMax = 80, .exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(45, -60, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  toggle_doinker();
  chassis.moveToPoint(45, -60, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.move(60, -60);
  pros::delay(200);

  // doinker out corner
  chassis.move(70);
  pros::delay(500);
  chassis.turnToHeading(0, {.voltMin = 127, .exitRange = 10, .timeout = 500}).waitUntilDone();

  chassis.turnToHeading(295, {.voltMax = 80, .exitRange = 4}).waitUntilDone();
  toggle_doinker();
  toggle_clamp();
  pros::delay(200);
  chassis.move(-60);
  pros::delay(300);
  intake.setDirection(REVERSE);
  pros::delay(300);

  chassis.moveDistance(16, {.voltMax = 80, .exitRange = 2}).waitUntilDone();
  intake.setDirection(FORWARDS);
  chassis.moveToPoint(59, -3, {.voltMax = 80, .exitRange = 2}).waitUntilDone();

  chassis.turnToPoint(63, 60, {.forwards = false, .voltMax = 80, .exitRange = 2}).waitUntilDone();
  chassis.moveDistance(-19, {.forwards = false, .voltMax = 40, .exitRange = 2})
      .waitUntilDistance(16);
  toggle_clamp();
  chassis.waitUntilDone();

  chassis.turnToHeading(20, {.voltMax = 80, .exitRange = 1, .timeout = 2000}).waitUntilDone();
  toggle_doinker();
  chassis.move(80);
  pros::delay(700);
  chassis.turnToHeading(270, {.voltMin = 127, .exitRange = 10, .timeout = 500}).waitUntilDone();

  chassis.turnToHeading(225, {.voltMax = 80, .exitRange = 1, .timeout = 600}).waitUntilDone();
  toggle_doinker();
  toggle_clamp();
  pros::delay(100);
  chassis.move(-127);
  pros::delay(400);
  chassis.move(0);

  chassis.moveDistance(7, {.voltMax = 40, .voltMin = 40, .exitRange = 1}).waitUntilDone();
}