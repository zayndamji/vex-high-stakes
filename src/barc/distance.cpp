#include "barc/distance.hpp"
#include "barc/util.hpp"
#include "config.hpp"

using namespace barc;

DistanceOdometry::DistanceOdometry(pros::Distance &distance, barc::Odometry &odometry)
    : distance(distance), odometry(odometry) {}

void DistanceOdometry::updateOdometry() {
  double heading = twoWheelOdometry.getPose().theta;
  float angledDistanceToWall = mmToIn(distance.get_distance());

  if (angledDistanceToWall > 36)
    return;

  float angleDiff = fmod(heading, 90);
  if (angleDiff > 45)
    angleDiff = angleDiff - 90;
  angleDiff = fabs(angleDiff);

  if (angleDiff > 10)
    return;

  float actualDistanceToWall = angledDistanceToWall * cosf(angleDiff);

  printf("%f, %f, %f\n", angledDistanceToWall, angleDiff, actualDistanceToWall);
}