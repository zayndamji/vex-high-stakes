#include "barc/chassis.hpp"
#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "barc/exitCondition.hpp"
#include "pros/misc.h"
#include "pros/rtos.hpp"
#include "barc/util.hpp"
#include <algorithm>
#include <cmath>

using namespace barc;

Chassis::Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
                 float trackWidth, float wheelDiameter, float rpm,
                 Odometry* odometry, PID lateralPID, PID angularPID,
                 ExitCondition lateralExit, ExitCondition angularExit, float slew)
  : leftMotors(leftMotors), rightMotors(rightMotors),
    trackWidth(trackWidth), wheelDiameter(wheelDiameter), rpm(rpm),
    odometry{odometry}, lateralPID(lateralPID), angularPID(angularPID),
    lateralExit(lateralExit), angularExit(angularExit), slew(slew) {
  this->run();
};

void Chassis::setMovementsEnabled(bool enabled) {
  movementsEnabled = enabled;
  printf("Set movements enabled to %d\n", enabled);
}

void Chassis::queue(Movement movement) {
  movementsEnabled = true;
  movements.push(movement);
  printf("Queued movement type %d\n", movement.type);
}

void Chassis::waitUntilDone(int numOfMovements) {
  // if queue is empty, movements have been completed
  if (movements.size() == 0) return;

  // wait until movement number increments
  int currentMovementNumber = movementNumber;
  while (movementNumber < currentMovementNumber+numOfMovements) {
    pros::delay(10);
  }

  printf("Movement has been completed\n");
}

void Chassis::stop() {
  move(0);
}

void Chassis::move(int voltage) {
  move(voltage, voltage);
}

void Chassis::move(int leftVoltage, int rightVoltage) {
  movementsEnabled = false;
  leftMotors->move(leftVoltage);
  rightMotors->move(rightVoltage);
  printf("Moving drivetrain at voltage %d, %d\n", leftVoltage, rightVoltage);
}

void Chassis::runMovement(Movement movement) {
  switch (movement.type) {
    case MOVE_TO_POINT:
      moveToPoint(movement);
      break;
    case TURN_TO_POINT:
      turnToPoint(movement);
      break;
  }
}

void Chassis::run() {
  if (movementsTask == nullptr) {
    movementsTask = new pros::Task {[&] {
      while (true) {
        if (movementsEnabled) {
          if (movements.size() > 0) {
            printf("Starting to run movement type %d\n", movements.front().type);
            runMovement(movements.front());

            movements.pop();
            movementNumber += 1;
          }
        }

        pros::delay(10);
      }
    }};
  }
}

void Chassis::moveToPoint(Movement movement) {
  // reset PIDs and exit conditions
  lateralPID.reset();
  lateralExit.reset();
  angularPID.reset();

  // variables used for move to point loop
  Pose lastPose = odometry->getPose(true);
  bool close = false;
  float prevLateralOut = 0;
  float prevAngularOut = 0;
  std::optional<bool> prevSide = std::nullopt;

  // calculate target pose in standard form
  Pose target { movement.x, movement.y };
  target.theta = lastPose.angle(target);

  printf("Starting movement to %f, %f\n", movement.x, movement.y);

  while ((!lateralExit.getExit() || !close) && movementsEnabled) {
    const Pose pose = odometry->getPose(true, true);
    lastPose = pose;

    // calculate distance to the target point
    const float distTarget = pose.distance(target);

    // check if the robot is close enough to the target to start settling
    if (distTarget < 7.5 && close == false) {
      close = true;
      movement.maxSpeed = fmax(fabs(prevLateralOut), 60);
    }

    // motion chaining
    const bool side =
        (pose.y - target.y) * -sin(target.theta) <= (pose.x - target.x) * cos(target.theta) + movement.earlyExitRange;
    if (prevSide == std::nullopt) prevSide = side;
    const bool sameSide = side == prevSide;

    // exit if close
    if (!sameSide && movement.minSpeed != 0) break;
    prevSide = side;

    // calculate error
    const float adjustedRobotTheta = movement.forwards ? pose.theta : pose.theta + M_PI;
    const float angularError = barc::angleError(adjustedRobotTheta, pose.angle(target));
    float lateralError = pose.distance(target) * cos(barc::angleError(pose.theta, pose.angle(target)));

    // lateral exit conditions
    lateralExit.update(lateralError);

    // get output from PIDs
    float lateralOut = lateralPID.update(lateralError);
    float angularOut = angularPID.update(radToDeg(angularError));
    if (close) angularOut = 0;

    // apply restrictions on angular speed
    angularOut = std::clamp(angularOut, -movement.maxSpeed, movement.maxSpeed);
    angularOut = slewValue(angularOut, prevAngularOut, slew);

    // apply restrictions on lateral speed
    lateralOut = std::clamp(lateralOut, -movement.maxSpeed, movement.maxSpeed);
    // constrain lateral output by max accel
    // but not for decelerating, since that would interfere with settling
    if (!close) lateralOut = slewValue(lateralOut, prevLateralOut, slew);

    // prevent moving in the wrong direction
    if (movement.forwards && !close) lateralOut = std::fmax(lateralOut, 0);
    else if (!movement.forwards && !close) lateralOut = std::fmin(lateralOut, 0);

    // constrain lateral output by the minimum speed
    if (movement.forwards && lateralOut < fabs(movement.minSpeed) && lateralOut > 0) lateralOut = fabs(movement.minSpeed);
    if (!movement.forwards && -lateralOut < fabs(movement.minSpeed) && lateralOut < 0) lateralOut = -fabs(movement.minSpeed);

    // update previous output
    prevAngularOut = angularOut;
    prevLateralOut = lateralOut;

    // ratio the speeds to respect the max speed
    float leftPower = lateralOut + angularOut;
    float rightPower = lateralOut - angularOut;
    const float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / movement.maxSpeed;
    if (ratio > 1) {
      leftPower /= ratio;
      rightPower /= ratio;
    }

    leftMotors->move(leftPower);
    rightMotors->move(rightPower);

    pros::delay(10);
  }

  printf("Finished movement to %f, %f\n", movement.x, movement.y);
}

void Chassis::turnToPoint(Movement movement) {
  
}