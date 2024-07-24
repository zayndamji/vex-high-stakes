#pragma once

#include "main.h"

void setPosition(float x, float y, float theta);
void moveToPoint(float x, float y, lemlib::MoveToPointParams params = {}, bool async = false, int timeout = 2000);
void moveToPose(float x, float y, float theta, lemlib::MoveToPoseParams params = {}, bool async = false, int timeout = 2000);
void turnToPoint(float x, float y, lemlib::TurnToPointParams params = {}, bool async = false, int timeout = 1500);
void turnToHeading(float theta, lemlib::TurnToHeadingParams params = {}, bool async = false, int timeout = 1500);