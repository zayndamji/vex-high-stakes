#pragma once

#include "barc/trackingWheel.hpp"
#include "barc/pose.hpp"
#include "pros/imu.hpp"

namespace barc {

class Odometry {
  public:
    Odometry(TrackingWheel& vertical, TrackingWheel& horizontal, pros::Imu& imu);
    Pose getPose(bool radians = false, bool standardPos = false);
    void setPose(Pose pose, bool radians);
    void update();
    void run();

  private:
    TrackingWheel& vertical;
    TrackingWheel& horizontal;
    pros::Imu& imu;

    float prevVertical = 0;
    float prevHorizontal = 0;
    float prevImu = 0;

    Pose odomPose = {0, 0, 0};
    
    pros::Task* trackingTask = nullptr;
};

}