#include "barc/test.hpp"
#include "config.hpp"
#include "intake.hpp"

using namespace barc;

void barc::trackDistance(Chassis &chassis, Odometry &odometry, int voltage, int ms) {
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