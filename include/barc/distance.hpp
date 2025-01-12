#pragma once

#include "barc/pose.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"
#include "pros/rtos.hpp"

namespace barc {

class DistanceOdometry {
public:
  DistanceOdometry(pros::Distance &distance, float distanceSensorHeadingOffset,
                   float distanceFromLadderToCenter);
  Pose updateOdometry(Pose currentPose);
  void setEnabled(bool enabled);

private:
  pros::Distance &distance;
  uint32_t prevTime = pros::millis();
  bool enabled = false;

  // distance sensor constants
  float distanceSensorHeadingOffset;
  float distanceFromLadderToCenter;
};

} // namespace barc