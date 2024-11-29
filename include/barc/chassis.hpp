#pragma once

#include "barc/exitCondition.hpp"
#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "pros/motor_group.hpp"
#include <queue>

namespace barc {

enum MovementType {
  MOVE_TO_POINT = 0,
  TURN_TO_POINT
};

struct Movement {
  MovementType type;
  bool forwards;
  int maxSpeed;
  int minSpeed;
  float earlyExitRange;
};

class Chassis {
  public:
    Chassis(pros::MotorGroup* leftMotors, pros::MotorGroup* rightMotors,
            float trackWidth, float wheelDiameter, float rpm,
            Odometry* odometry, PID lateralPID, PID angularPID,
            ExitCondition lateralExit, ExitCondition angularExit,
            float slew);

    void setMovementsEnabled(bool enabled);
    void queue(Movement movement);
    void waitUntilDone(int numOfMovements = 1);

  private:
    pros::MotorGroup* leftMotors;
    pros::MotorGroup* rightMotors;

    float trackWidth;
    float wheelDiameter;
    float rpm;

    Odometry* odometry;
    PID lateralPID;
    PID angularPID;
    ExitCondition lateralExit;
    ExitCondition angularExit;

    float slew;

    bool movementsEnabled = true;
    std::queue<Movement> movements;
    pros::Task* movementsTask = nullptr;
    int movementNumber = 0;

    void runMovement(Movement movement);
    void run();

    void moveToPoint(Movement movement);
    void turnToPoint(Movement movement);
};

}