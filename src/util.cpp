#include "util.h"

float deadzone(float input, float threshold){
    if (fabs(input) < threshold) {
        return(0);
    }
    return(input);
}

float reduceNegative180to180(float angle){
    while(!(angle >= -180 && angle < 180)) {
        if( angle < -180 ) { angle += 360; }
        if(angle >= 180) { angle -= 360; }
    }
    return(angle);
}

float reduce0to360(float angle){
    while(!(angle >= 0 && angle < 360)) {
        if( angle < 0 ) { angle += 360; }
        if(angle >= 360) { angle -= 360; }
    }
    return(angle);
}

float reduceNegative90to90(float angle) {
  while(!(angle >= -90 && angle < 90)) {
    if( angle < -90 ) { angle += 180; }
    if(angle >= 90) { angle -= 180; }
  }
  return(angle);
}

float clamp(float input, float min, float max){
  if( input > max ){ return(max); }
  if(input < min){ return(min); }
  return(input);
}

float toRad(float angleDeg){
  return(angleDeg/(180.0/M_PI));
}
float toDeg(float angleRad){
  return(angleRad*(180/M_PI));
}

float toVolt(float pct){
  return(pct*12/100.0);
}

float toMiliVolt(float pct){
  return(pct*120);
}