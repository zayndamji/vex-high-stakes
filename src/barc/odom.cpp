#include "barc/odom.hpp"
#include "barc/util.hpp"

using namespace barc;

Odometry::Odometry(TrackingWheel* vertical, TrackingWheel* horizontal, pros::Imu* imu)
  : vertical(vertical), horizontal(horizontal), imu(imu) {
  this->run();
}

Pose Odometry::getPose(bool radians, bool standardPos) {
  Pose pose = odomPose;

  if (standardPos) pose.theta = M_PI_2 - pose.theta;
  if (!radians) pose.theta = radToDeg(pose.theta);

  return pose;
}

void Odometry::setPose(Pose pose, bool radians) {
  if (radians) odomPose = pose;
  else odomPose = Pose(pose.x, pose.y, degToRad(pose.theta));
}

void Odometry::update() {
  // get the current sensor values
  float verticalRaw = vertical->getDistanceTraveled();;
  float horizontalRaw = horizontal->getDistanceTraveled();
  float imuRaw = imu->get_rotation();

  // calculate the change in sensor values
  float deltaVertical = verticalRaw - prevVertical;
  float deltaHorizontal = horizontalRaw - prevHorizontal;
  float deltaImu = imuRaw - prevImu;

  // update the previous sensor values
  prevVertical = verticalRaw;
  prevHorizontal = horizontalRaw;
  prevImu = imuRaw;

  // calculate the heading of the robot
  float heading = odomPose.theta + deltaImu;
  float avgHeading = odomPose.theta + deltaImu / 2;

  // get offsets
  float verticalOffset = vertical->getOffset();
  float horizontalOffset = horizontal->getOffset();

  // calculate local x and y
  float localX = 0;
  float localY = 0;

  if (deltaImu == 0) { // prevent divide by 0
    localX = deltaHorizontal;
    localY = deltaVertical;
  } else {
    localX = 2 * sin(deltaImu / 2) * (deltaHorizontal / deltaImu + horizontalOffset);
    localY = 2 * sin(deltaImu / 2) * (deltaVertical / deltaImu + verticalOffset);
  }

  // save previous pose
  Pose prevPose = odomPose;

  // calculate global x and y
  odomPose.x += localY * sin(avgHeading);
  odomPose.y += localY * cos(avgHeading);
  odomPose.x += localX * -cos(avgHeading);
  odomPose.y += localX * sin(avgHeading);
  odomPose.theta = heading;
}

void Odometry::run() {
  if (trackingTask == nullptr) {
    trackingTask = new pros::Task {[&] {
      while (true) {
        update();
        pros::delay(10);
      }
    }};
  }
}