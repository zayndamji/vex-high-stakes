#include "util.h"

float deadzone(float input, float threshold) {
  if (fabs(input) < threshold) {
    return 0;
  }

  return input;
}

float reduceNegative180to180(float angle) {
  while (!(angle >= -180 && angle < 180)) {
    if (angle < -180) {
      angle += 360;
    }

    if (angle >= 180) {
      angle -= 360;
    }
  }

  return angle;
}

float reduce0to360(float angle) {
  while(!(angle >= 0 && angle < 360)) {
    if (angle < 0) {
      angle += 360;
    }

    if (angle >= 360) {
      angle -= 360;
    }
  }

  return angle;
}

float reduceNegative90to90(float angle) {
  while (!(angle >= -90 && angle < 90)) {
    if (angle < -90) {
      angle += 180;
    }

    if (angle >= 90) {
      angle -= 180;
    }
  }

  return angle;
}

float clamp(float input, float min, float max) {
  if (input > max) {
    return max;
  }

  if (input < min) {
    return min;
  }

  return input;
}

float toRad(float deg) {
  return deg * (M_PI / 180.0);
}

float toDeg(float rad) {
  return rad * (180.0 / M_PI);
}

float toVolt(float pct) {
  return pct * (12.0 / 100.0);
}

float toMiliVolt(float pct) {
  return pct * 120;
}