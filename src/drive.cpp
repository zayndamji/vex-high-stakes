#include "config.h"
#include "main.h"

void setPosition(float x, float y, float theta) {
  if (color == 1) {
    theta = 360-theta;
    x = -x;
  }

  // printf("setPosition: (%.1lf, %.1lf, %.1lf)\n", x, y, theta);

  inertial.set_heading(theta);
  chassis.setPose(x, y, theta);

  // printf("Timestamp: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
}

void moveToPoint(float x, float y, lemlib::MoveToPointParams params, bool async, int timeout) {
  if (color == 1) {
    x = -x;
  }

  // printf("moveToPoint: (%.1lf, %.1lf)%s\n", x, y, (async ? " (ASYNC)" : ""));

  chassis.moveToPoint(x, y, timeout, params, async);

  // if (async) {
  //   printf("Cannot verify moveToPoint (%.1lf, %.1lf) because the movement is async.\n", x, y);
  // } else {
  //   printf("moveToPoint (%.1lf, %.1lf) - actual end location: (%.1lf, %.1lf, %.1lf)\n", x, y, chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
  //   // printf("GPS Pos: left (%.1lf, %.1lf, %.1lf) err %.4lf right (%.1lf, %.1lf, %.1lf) err %.4lf \n", leftGPS.get_position_x()*39.3701, leftGPS.get_position_y()*39.3701, leftGPS.get_heading(), leftGPS.get_error(), rightGPS.get_position_x()*39.3701, rightGPS.get_position_y()*39.3701, rightGPS.get_heading(), rightGPS.get_error());
  //   // printf("Diff between GPS and Odom: left (%.1lf, %.1lf) right (%.1lf, %.1lf)\n", (leftGPS.get_position_x()*39.3701)-chassis.getPose().x, (leftGPS.get_position_y()*39.3701)-chassis.getPose().y, (rightGPS.get_position_x()*39.3701)-chassis.getPose().x, (rightGPS.get_position_y()*39.3701)-chassis.getPose().y);
  //   printf("Timestamp: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
  // }
}

void moveToPose(float x, float y, float theta, lemlib::MoveToPoseParams params, bool async, int timeout) {
  if (color == 1) {
    theta = 360-theta;
    x = -x;
  }

  // printf("moveToPose: (%.1lf, %.1lf, %.1lf)%s\n", x, y, theta, (async ? " (ASYNC)" : ""));

  chassis.moveToPose(x, y, theta, timeout, params, async);

  // if (async) {
  //   printf("Cannot verify moveToPose (%.1lf, %.1lf, %.1lf) because the movement is async.\n", x, y, theta);
  // } else {
  //   printf("moveToPose (%.1lf, %.1lf, %.1lf) - actual end location: (%.1lf, %.1lf, %.1lf)\n", x, y, theta, chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
  //   // printf("GPS Pos: left (%.1lf, %.1lf, %.1lf) err %.4lf right (%.1lf, %.1lf, %.1lf) err %.4lf \n", leftGPS.get_position_x()*39.3701, leftGPS.get_position_y()*39.3701, leftGPS.get_heading(), leftGPS.get_error(), rightGPS.get_position_x()*39.3701, rightGPS.get_position_y()*39.3701, rightGPS.get_heading(), rightGPS.get_error());
  //   // printf("Diff between GPS and Odom: left (%.1lf, %.1lf) right (%.1lf, %.1lf)\n", (leftGPS.get_position_x()*39.3701)-chassis.getPose().x, (leftGPS.get_position_y()*39.3701)-chassis.getPose().y, (rightGPS.get_position_x()*39.3701)-chassis.getPose().x, (rightGPS.get_position_y()*39.3701)-chassis.getPose().y);
  //   printf("Timestamp: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
  // }
}

void turnToPoint(float x, float y, lemlib::TurnToPointParams params, bool async, int timeout) {
  if (color == 1) {
    x = -x;
  }

  // printf("turnToPoint: (%.1lf, %.1lf)%s\n", x, y, (async ? " (ASYNC)" : ""));

  chassis.turnToPoint(x, y, timeout, params, async);
  
  // if (async) {
  //   printf("Cannot verify turntoPoint (%.1lf, %.1lf) because the movement is async.\n", x, y);
  // } else {
  //   printf("turnToPoint (%.1lf, %.1lf) - end heading: %.1lf\n", x, y, chassis.getPose().theta);
  //   // printf("GPS Pos: left (%.1lf, %.1lf, %.1lf) err %.4lf right (%.1lf, %.1lf, %.1lf) err %.4lf \n", leftGPS.get_position_x()*39.3701, leftGPS.get_position_y()*39.3701, leftGPS.get_heading(), leftGPS.get_error(), rightGPS.get_position_x()*39.3701, rightGPS.get_position_y()*39.3701, rightGPS.get_heading(), rightGPS.get_error());
  //   // printf("Diff between GPS and Odom: left (%.1lf, %.1lf) right (%.1lf, %.1lf)\n", (leftGPS.get_position_x()*39.3701)-chassis.getPose().x, (leftGPS.get_position_y()*39.3701)-chassis.getPose().y, (rightGPS.get_position_x()*39.3701)-chassis.getPose().x, (rightGPS.get_position_y()*39.3701)-chassis.getPose().y);
  //   printf("Timestamp: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
  // }
}

void turnToHeading(float theta, lemlib::TurnToHeadingParams params, bool async, int timeout) {
  if (color == 1) {
    theta = 360-theta;
  }

  // printf("turnToHeading: %.1lf%s\n", theta, (async ? " (ASYNC)" : ""));

  chassis.turnToHeading(theta, timeout, params, async);

  // if (async) {
  //   printf("Cannot verify turnToHeading %.1lf because the movement is async.\n", theta);
  // } else {
  //   printf("turnToHeading %.1lf - actual end heading: %.1lf\n", theta, chassis.getPose().theta);
  //   // printf("GPS Pos: left (%.1lf, %.1lf, %.1lf) err %.4lf right (%.1lf, %.1lf, %.1lf) err %.4lf \n", leftGPS.get_position_x()*39.3701, leftGPS.get_position_y()*39.3701, leftGPS.get_heading(), leftGPS.get_error(), rightGPS.get_position_x()*39.3701, rightGPS.get_position_y()*39.3701, rightGPS.get_heading(), rightGPS.get_error());
  //   // printf("Diff between GPS and Odom: left (%.1lf, %.1lf) right (%.1lf, %.1lf)\n", (leftGPS.get_position_x()*39.3701)-chassis.getPose().x, (leftGPS.get_position_y()*39.3701)-chassis.getPose().y, (rightGPS.get_position_x()*39.3701)-chassis.getPose().x, (rightGPS.get_position_y()*39.3701)-chassis.getPose().y);
  //   printf("Timestamp: %.3lf seconds.\n", (stopwatch.get() / 1000.0));
  // }
}