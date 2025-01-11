#include "barc/distance.hpp"
#include "barc/log.hpp"
#include "barc/pose.hpp"
#include "barc/util.hpp"
#include "pros/rtos.hpp"
#include <cmath>

using namespace barc;

DistanceOdometry::DistanceOdometry(pros::Distance &distance) : distance(distance) {
  prevTime = pros::millis();
}

Pose DistanceOdometry::updateOdometry(Pose currentPose) {
  if (!enabled)
    return currentPose;

  if (fabs(currentPose.x) < 24 && fabs(currentPose.y) < 24)
    return currentPose;

  float heading = currentPose.theta;

  float angleDiff = fmod(heading, 90);
  if (angleDiff > 45)
    angleDiff = angleDiff - 90;
  angleDiff = fabs(angleDiff);

  if (angleDiff > 5)
    return currentPose;

  float angledDistanceToLadder = mmToIn(distance.get_distance());
  float distanceToLadder = angledDistanceToLadder * cosf(degToRad(angleDiff));

  if (distanceToLadder > 24)
    return currentPose;

  const float distanceFromLadderToCenter = 31.0709;
  float distanceToCenterOfField = distanceFromLadderToCenter + distanceToLadder;

  logMessage(DEBUG, "Distance: %f, %f, %f, %f, %f, %f, %f\n", currentPose.x, currentPose.y, heading,
             angledDistanceToLadder, angleDiff, distanceToLadder, distanceToCenterOfField);

  if ((fabs(heading - 0) < 5 || fabs(360 - heading) < 5) && currentPose.x > 0) {
    prevTime = pros::millis();
    return Pose{distanceToCenterOfField, currentPose.y, currentPose.theta};
  } else if (fabs(heading - 90) < 5 && currentPose.y > 0) {
    prevTime = pros::millis();
    return Pose{currentPose.x, distanceToCenterOfField, currentPose.theta};
  } else if (fabs(heading - 180) < 5 && currentPose.x < 0) {
    prevTime = pros::millis();
    return Pose{-distanceToCenterOfField, currentPose.y, currentPose.theta};
  } else if (fabs(heading - 270) < 5 && currentPose.y < 0) {
    prevTime = pros::millis();
    return Pose{currentPose.x, -distanceToCenterOfField, currentPose.theta};
  }

  return currentPose;
}

void DistanceOdometry::setEnabled(bool enabled) { this->enabled = enabled; }