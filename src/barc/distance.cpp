#include "barc/distance.hpp"
#include "barc/pose.hpp"
#include "barc/util.hpp"
#include "pros/rtos.hpp"
#include <cmath>

using namespace barc;

DistanceOdometry::DistanceOdometry(pros::Distance &distance) : distance(distance) {
  prevTime = pros::millis();
}

Pose DistanceOdometry::updateOdometry(Pose currentPose) {
  float angledDistanceToWallMm = distance.get_distance();
  if (angledDistanceToWallMm == prevDistance)
    return currentPose;
  prevDistance = angledDistanceToWallMm;

  if (!enabled)
    return currentPose;

  if (pros::millis() - prevTime < 5000)
    return currentPose;

  if (fabs(currentPose.x) < 48 && fabs(currentPose.y) < 48)
    return currentPose;

  float heading = currentPose.theta;

  float angleDiff = fmod(heading, 90);
  if (angleDiff > 45)
    angleDiff = angleDiff - 90;
  angleDiff = fabs(angleDiff);

  if (angleDiff > 5)
    return currentPose;

  float angledDistanceToWall = mmToIn(angledDistanceToWallMm);
  float distanceToWall = angledDistanceToWall * cosf(degToRad(angleDiff));

  if (distanceToWall > 24)
    return currentPose;

  const float distanceFromFieldWallToCenter = 65.75;
  float distanceToCenterOfField = distanceFromFieldWallToCenter - distanceToWall;

  if ((fabs(heading - 0) < 5 || fabs(360 - heading) < 5) && currentPose.y > 0) {
    printf("%f, %f, %f, %f, %f, %f, %f\n", currentPose.x, currentPose.y, heading,
           angledDistanceToWall, angleDiff, distanceToWall, distanceToCenterOfField);
    prevTime = pros::millis();
    return Pose{currentPose.x, distanceToCenterOfField, currentPose.theta};
  } else if (fabs(heading - 90) < 5 && currentPose.x > 0) {
    printf("%f, %f, %f, %f, %f, %f, %f\n", currentPose.x, currentPose.y, heading,
           angledDistanceToWall, angleDiff, distanceToWall, distanceToCenterOfField);
    prevTime = pros::millis();
    return Pose{distanceToCenterOfField, currentPose.y, currentPose.theta};
  } else if (fabs(heading - 180) < 5 && currentPose.y < 0) {
    printf("%f, %f, %f, %f, %f, %f, %f\n", currentPose.x, currentPose.y, heading,
           angledDistanceToWall, angleDiff, distanceToWall, distanceToCenterOfField);
    prevTime = pros::millis();
    return Pose{currentPose.x, -distanceToCenterOfField, currentPose.theta};
  } else if (fabs(heading - 270) < 5 && currentPose.x < 0) {
    printf("%f, %f, %f, %f, %f, %f, %f\n", currentPose.x, currentPose.y, heading,
           angledDistanceToWall, angleDiff, distanceToWall, distanceToCenterOfField);
    prevTime = pros::millis();
    return Pose{-distanceToCenterOfField, currentPose.y, currentPose.theta};
  }

  return currentPose;
}

void DistanceOdometry::setEnabled(bool enabled) { this->enabled = enabled; }