/**
 * \file config.h
 */

#ifndef _GT_UTIL_H_
#define _GT_UTIL_H_

#include "main.h"

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

float deadzone(float input, float threshold);
float reduceNegative180to180(float angle);
float reduce0to360(float angle);
float clamp(float input, float min, float max);
float toRad(float angleDeg);
float toDeg(float angleRad);
float toVolt(float pct);
float toMiliVolt(float pct);

#endif // _GT_UTIL_H_