#pragma once

#include "barc/pose.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"

namespace barc {

class DistanceOdometry {
public:
  DistanceOdometry(pros::Distance &distance);
  Pose updateOdometry(Pose currentPose);

private:
  pros::Distance &distance;
};

} // namespace barc