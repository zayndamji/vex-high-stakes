#pragma once

#include "barc/exitCondition.hpp"
#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "pros/motor_group.hpp"
#include <queue>

namespace barc {

enum MovementType { MOVE_TO_POINT = 0, TURN_TO_POINT, TURN_TO_HEADING };

struct Movement {
  MovementType type;
  bool forwards = true;
  float x = 0;
  float y = 0;
  float theta = 0;
  float voltMax = 127;
  float voltMin = 0;
  float exitRange = 0;
};

class Chassis {
public:
  Chassis(pros::MotorGroup &leftMotors, pros::MotorGroup &rightMotors,
          float trackWidth, float wheelDiameter, float rpm, Odometry &odometry,
          PID &lateralPID, PID &angularPID, ExitCondition &lateralExit,
          ExitCondition &angularExit, float slew);

  void setMovementsEnabled(bool enabled);
  void queue(MovementType type, Movement movement);
  void queue(Movement movement);
  void waitUntilDone(int numOfMovements = 1);

  void stop();
  void move(int voltage);
  void move(int leftVoltage, int rightVoltage);
  void setBrakeMode(pros::motor_brake_mode_e brakeMode);

  void run();

  void arcade(int throttle, int turn);

private:
  pros::MotorGroup &leftMotors;
  pros::MotorGroup &rightMotors;

  float trackWidth;
  float wheelDiameter;
  float rpm;

  Odometry &odometry;
  PID &lateralPID;
  PID &angularPID;
  ExitCondition &lateralExit;
  ExitCondition &angularExit;

  float slew;

  bool movementsEnabled = true;
  std::queue<Movement> movements;
  pros::Task *movementsTask = nullptr;
  int movementNumber = 0;

  void runMovement(Movement movement);

  void moveToPoint(Movement movement);
  void turnToPoint(Movement movement);
  void turnToHeading(Movement movement);
};

} // namespace barc