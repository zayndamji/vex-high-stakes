#include "main.h"

void setPosition(float x, float y, float theta) {
  if (color == 0) {
    inertial.set_heading(theta);
    chassis.setPose(x, y, theta);
  } else {
    inertial.set_heading(360-theta);
    chassis.setPose(-x, y, theta);
  }
}

void moveToPoint(float x, float y, lemlib::MoveToPointParams params, bool async, int timeout) {
  if (color == 0) {
    chassis.moveToPoint(x, y, timeout, params, async);
  } else {
    chassis.moveToPoint(-x, y, timeout, params, async);
  }
}

void moveToPose(float x, float y, float theta, lemlib::MoveToPoseParams params, bool async, int timeout) {
  if (color == 0) {
    chassis.moveToPose(x, y, theta, timeout, params, async);
  } else {
    chassis.moveToPose(-x, y, theta, timeout, params, async);
  }
}

void turnToPoint(float x, float y, lemlib::TurnToPointParams params, bool async, int timeout) {
  if (color == 0) {
    chassis.turnToPoint(x, y, timeout, params, async);
  } else {
    chassis.turnToPoint(-x, y, timeout, params, async);
  }
}

void turnToHeading(float theta, lemlib::TurnToHeadingParams params, bool async, int timeout) {
  if (color == 0) {
    chassis.turnToHeading(theta, timeout, params, async);
  } else {
    chassis.turnToHeading(360-theta, timeout, params, async);
  }
}