#pragma once

#include "barc/pose.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"
#include "pros/rtos.hpp"

namespace barc {

class DistanceOdometry {
public:
  DistanceOdometry(pros::Distance &distance);
  Pose updateOdometry(Pose currentPose);
  void setEnabled(bool enabled);

private:
  pros::Distance &distance;
  uint32_t prevDistance = 0;
  uint32_t prevTime = pros::millis();
  bool enabled = false;
};

} // namespace barc