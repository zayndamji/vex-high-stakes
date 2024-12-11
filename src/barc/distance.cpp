#include "barc/distance.hpp"
#include "barc/pose.hpp"
#include "barc/util.hpp"
#include <cmath>

using namespace barc;

DistanceOdometry::DistanceOdometry(pros::Distance &distance) : distance(distance) {}

Pose DistanceOdometry::updateOdometry(Pose currentPose) {
  float angledDistanceToWall = mmToIn(distance.get_distance());

  if (angledDistanceToWall > 36)
    return currentPose;

  double heading = currentPose.theta;

  float angleDiff = fmod(heading, 90);
  if (angleDiff > 45)
    angleDiff = angleDiff - 90;
  angleDiff = fabs(angleDiff);

  if (angleDiff > 5)
    return currentPose;

  float actualDistanceToWall = angledDistanceToWall * cosf(degToRad(angleDiff));

  const float distanceFromFieldWallToCenter = 65.75;
  float distanceToCenterOfField = distanceFromFieldWallToCenter - actualDistanceToWall;

  printf("%f, %f, %f, %f\n", angledDistanceToWall, angleDiff, actualDistanceToWall,
         distanceToCenterOfField);

  if (fabs(heading - 0) < 10 || fabs(360 - heading) < 10) {
    return Pose{currentPose.x, distanceToCenterOfField, currentPose.theta};
  } else if (fabs(heading - 90) < 10) {
    return Pose{distanceToCenterOfField, currentPose.y, currentPose.theta};
  } else if (fabs(heading - 180) < 10) {
    return Pose{currentPose.x, -distanceToCenterOfField, currentPose.theta};
  } else if (fabs(heading - 270) < 10) {
    return Pose{-distanceToCenterOfField, currentPose.y, currentPose.theta};
  }

  return currentPose;
}