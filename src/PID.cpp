#include "main.h"

PID::PID(float error, float kp, float ki, float kd, float starti) :
  error(error),
  kp(kp),
  ki(ki),
  kd(kd),
  starti(starti)
{};

PID::PID(float error, float kp, float ki, float kd, float starti, float settleError, float settleTime, float timeout) :
  error(error),
  kp(kp),
  ki(ki),
  kd(kd),
  starti(starti),
  settleError(settleError),
  settleTime(settleTime),
  timeout(timeout)
{};

float PID::compute(float error){
  if (fabs(error) < starti){
    accumulatedError+=error;
  }
  if ((error>0 && previousError<0)||(error<0 && previousError>0)){ 
    accumulatedError = 0; 
  } 

  output = kp*error + ki*accumulatedError + kd*(error-previousError);

  previousError=error;

  if(fabs(error)<settleError){
    timeSpentSettled+=10;
  } else {
    timeSpentSettled = 0;
  }

  timeSpentRunning+=10;

  return output;
}

bool PID::isSettled(){
  if (timeSpentRunning>timeout && timeout != 0){
    return(true);
  } 
  if (timeSpentSettled>settleTime){
    return(true);
  }
  return(false);
}