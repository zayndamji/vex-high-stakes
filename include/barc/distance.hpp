#pragma once

#include "barc/odom.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"

namespace barc {

class DistanceOdometry {
public:
  DistanceOdometry(pros::Distance &distance, barc::Odometry &odometry);
  void updateOdometry();

private:
  pros::Distance &distance;
  barc::Odometry &odometry;
};

} // namespace barc