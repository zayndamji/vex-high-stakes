#pragma once
#ifndef _GT_PID_H_
#define _GT_PID_H_
#include "main.h"

class PID
{
public:
  float error = 0;
  float kp = 0;
  float ki = 0;
  float kd = 0;
  float starti = 0;
  float settleError = 0;
  float settleTime = 0;
  float timeout = 0;
  float accumulatedError = 0;
  float previousError = 0;
  float output = 0;
  float timeSpentSettled = 0;
  float timeSpentRunning = 0;

  PID(float error, float kp, float ki, float kd, float starti, float settleError, float settleTime, float timeout);

  PID(float error, float kp, float ki, float kd, float starti);

  float compute(float error);

  bool isSettled();
};

#endif // _GT_PID_H_