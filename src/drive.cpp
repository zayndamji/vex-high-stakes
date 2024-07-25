#include "main.h"

void setPosition(float x, float y, float theta) {
  if (color == 1) {
    theta = 360-theta;
    x = -x;
  }

  printf("setPosition: (%.1lf, %.1lf, %.1lf)\n", x, y, theta);

  inertial.set_heading(theta);
  chassis.setPose(x, y, theta);
}

void moveToPoint(float x, float y, lemlib::MoveToPointParams params, bool async, int timeout) {
  if (color == 1) {
    x = -x;
  }

  printf("moveToPoint: (%.1lf, %.1lf)%s\n", x, y, (async ? " (ASYNC)" : ""));

  chassis.moveToPoint(x, y, timeout, params, async);
}

void moveToPose(float x, float y, float theta, lemlib::MoveToPoseParams params, bool async, int timeout) {
  if (color == 1) {
    theta = 360-theta;
    x = -x;
  }

  printf("moveToPose: (%.1lf, %.1lf, %.1lf)%s\n", x, y, theta, (async ? " (ASYNC)" : ""));

  chassis.moveToPose(x, y, theta, timeout, params, async);
}

void turnToPoint(float x, float y, lemlib::TurnToPointParams params, bool async, int timeout) {
  if (color == 1) {
    x = -x;
  }

  printf("turnToPoint: (%.1lf, %.1lf)%s\n", x, y, (async ? " (ASYNC)" : ""));

  chassis.turnToPoint(x, y, timeout, params, async);
}

void turnToHeading(float theta, lemlib::TurnToHeadingParams params, bool async, int timeout) {
  if (color == 1) {
    theta = 360-theta;
  }

  printf("turnToHeading: %.1lf%s\n", theta, (async ? " (ASYNC)" : ""));

  chassis.turnToHeading(theta, timeout, params, async);
}