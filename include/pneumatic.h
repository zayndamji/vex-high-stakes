#pragma once
#ifndef _GT_PNEUMATIC_H_
#define _GT_PNEUMATIC_H_
#include "main.h"


int controlPneumaticTask();
int controlLeftWing();
int controlRightWing();
void setWingsValue(int newVal);
int getWingsValue();
#endif //_GT_PNEUMATIC_H_