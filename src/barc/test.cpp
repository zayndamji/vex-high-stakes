#include "barc/test.hpp"
#include "config.hpp"
#include "intake.hpp"
#include "pros/misc.hpp"
#include <cmath>

using namespace barc;

void barc::trackDistanceOverDefinedTime(Chassis &chassis, Odometry &odometry, int voltage, int ms) {
  printf("Time (ms),X (in),Y (in),Theta (deg),Distance (in)\n");

  uint32_t start = pros::c::millis();
  Pose startPose = odometry.getPose();

  chassis.setMovementsEnabled(false);
  chassis.move(voltage);

  uint32_t last = pros::c::millis();
  while ((last - start) <= ms) {
    Pose pose = odometry.getPose();

    printf("%d,%f,%f,%f,%f\n", last - start, pose.x, pose.y, pose.theta, pose.distance(startPose));

    pros::c::task_delay_until(&last, 10);
  }
}

void barc::colorSortTest(Chassis &chassis) {
  intake.setColorSortEnabled(true);
  intake.setTaskEnabled(true);

  toggle_clamp();
  pros::delay(400);

  intake.setDirection(barc::FORWARDS);
  chassis.move(40);
  pros::delay(8000);
  chassis.move(0);
  intake.setDirection(STOPPED);
}

void barc::trackDistanceDriverControl(Chassis &chassis, Odometry &odometry,
                                      pros::Controller &controller) {
  double sumOfDistance = 0;
  double oldX = 0, oldY = 0;
  bool isEnabled = false;

  while (true) {
    if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
      Pose pose = odometry.getPose();
      double error = sqrt(pow(pose.x - 24, 2) + pow(pose.y - 24, 2));
      printf("%lf,(%lf %lf %lf),%lf,%lf%%\n", sumOfDistance, pose.x, pose.y, pose.theta, error,
             error / sumOfDistance * 100);

      odometry.setPose({24, 24, 90}, false);
      sumOfDistance = 0;
      oldX = 24;
      oldY = 24;

      isEnabled = !isEnabled;
    }

    if (!isEnabled) {
      continue;
    }

    Pose pose = odometry.getPose();
    double x = pose.x;
    double y = pose.y;

    sumOfDistance += sqrt(pow((x - oldX), 2) + pow((y - oldY), 2));

    oldX = x;
    oldY = y;

    int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

    chassis.arcade(leftY, rightX);

    pros::delay(20);
  }
}

void barc::driveAroundField(Chassis &chassis, Odometry &odometry) {
  chassis.moveToPoint(0, 96, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.turnToPoint(96, 96, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.moveToPoint(96, 96, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.turnToPoint(96, 0, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.moveToPoint(96, 0, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.turnToPoint(0, 0, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.moveToPoint(0, 0, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  chassis.turnToHeading(0, {.voltMax = 70, .voltMin = 5, .exitRange = 0.5}).waitUntilDone();
  pros::delay(1000);
  printf("%lf, %lf, %lf\n", odometry.getPose().x, odometry.getPose().y, odometry.getPose().theta);
}

void barc::basicMovement(Chassis &chassis, Odometry &odometry) {
  for (int i = 0; i < 3; i++) {
    chassis.moveDistance(24, {.voltMin = 10, .exitRange = 1}).waitUntilDone();
    chassis.move(0);
    pros::delay(1000);
    Pose pose = odometry.getPose();
    printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  }
  chassis.turnToHeading(180).waitUntilDone();
}

void barc::turnToHeading(Chassis &chassis, Odometry &odometry) {
  chassis.turnToHeading(90, {.exitRange = 0.5}).waitUntilDone();
  pros::delay(1000);
  Pose pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.turnToHeading(225, {.exitRange = 0.5}).waitUntilDone();
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.turnToHeading(315, {.exitRange = 0.5}).waitUntilDone();
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.turnToHeading(0, {.exitRange = 0.5}).waitUntilDone();
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
}

void barc::basicTurns(Chassis &chassis, Odometry &odometry) {
  chassis.turnToPoint(24, 24).waitUntilDone();
  chassis.move(0);
  pros::delay(1000);
  Pose pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.turnToPoint(-24, 24).waitUntilDone();
  chassis.move(0);
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.turnToHeading(45).waitUntilDone();
  chassis.move(0);
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
}

void barc::longMovement(Chassis &chassis, Odometry &odometry) {
  chassis.moveToPoint(-24, 72).waitUntilDone();
  pros::delay(1000);
  Pose pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.moveToPoint(0, -24, {.forwards = false}).waitUntilDone();
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.moveToPoint(0, 0).waitUntilDone();
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
}

void barc::driveDistance(Chassis &chassis, Odometry &odometry) {
  chassis.turnToHeading(50).waitUntilDone();
  chassis.moveDistance(24).waitUntilDone();
  pros::delay(1000);
  Pose pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
  chassis.turnToHeading(250).waitUntilDone();
  chassis.moveDistance(24).waitUntilDone();
  pros::delay(1000);
  pose = odometry.getPose();
  printf("%f, %f, %f\n", pose.x, pose.y, pose.theta);
}

void barc::climbTest(Chassis &chassis) {
  arm.setState(barc::SCORING_NEUTRAL);
  pros::delay(700);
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
