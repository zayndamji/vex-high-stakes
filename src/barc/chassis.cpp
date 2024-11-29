#include "barc/chassis.hpp"
#include "barc/odom.hpp"
#include "barc/pid.hpp"
#include "barc/exitCondition.hpp"
#include "pros/rtos.hpp"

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
}

void Chassis::queue(Movement movement) {
  movements.push(movement);
}

void Chassis::waitUntilDone(int numOfMovements) {
  // if queue is empty, movements have been completed
  if (movements.size() == 0) return;

  // wait until movement number increments
  int currentMovementNumber = movementNumber;
  while (movementNumber < currentMovementNumber+numOfMovements) {
    pros::delay(10);
  }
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
  
}

void Chassis::turnToPoint(Movement movement) {
  
}