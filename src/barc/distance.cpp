#include "barc/distance.hpp"
#include "barc/log.hpp"
#include "barc/pose.hpp"
#include "barc/util.hpp"
#include "pros/rtos.hpp"
#include <cmath>

using namespace barc;

DistanceOdometry::DistanceOdometry(pros::Distance &distance, float distanceSensorHeadingOffset,
                                   float distanceFromLadderToCenter)
    : distance(distance), distanceSensorHeadingOffset(distanceSensorHeadingOffset),
      distanceFromLadderToCenter(distanceFromLadderToCenter) {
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

  float distanceSensorReading = distance.get_distance();
  float angledDistanceToLadder = mmToIn(distanceSensorReading);
  float distanceToLadder = angledDistanceToLadder * cosf(degToRad(angleDiff));

  // const float distanceBetweenCenterAndSensor = 8.00; // inches
  // float xdistanceBetweenCenterAndSensor = distanceBetweenCenterAndSensor;

  if (distanceToLadder > 24)
    return currentPose;

  float distanceToCenterOfField = distanceFromLadderToCenter + distanceToLadder;

  float adjustedHeading = fmod(heading + distanceSensorHeadingOffset, 360);

  logMessage(DEBUG, "Distance: {%f, %f, %f}, %f, %f, %f, %f, %f, %f\n", currentPose.x,
             currentPose.y, heading, adjustedHeading, angleDiff, distanceSensorReading,
             angledDistanceToLadder, distanceToLadder, distanceToCenterOfField);

  if ((fabs(adjustedHeading - 0) < 5 || fabs(360 - adjustedHeading) < 5) && currentPose.y < 0) {
    prevTime = pros::millis();
    return Pose{currentPose.x, -distanceToCenterOfField, currentPose.theta};
  } else if (fabs(adjustedHeading - 90) < 5 && currentPose.x < 0) {
    prevTime = pros::millis();
    return Pose{-distanceToCenterOfField, currentPose.y, currentPose.theta};
  } else if (fabs(adjustedHeading - 180) < 5 && currentPose.y > 0) {
    prevTime = pros::millis();
    return Pose{currentPose.x, distanceToCenterOfField, currentPose.theta};
  } else if (fabs(adjustedHeading - 270) < 5 && currentPose.x > 0) {
    prevTime = pros::millis();
    return Pose{distanceToCenterOfField, currentPose.y, currentPose.theta};
  }

  return currentPose;
}

void DistanceOdometry::setEnabled(bool enabled) { this->enabled = enabled; }