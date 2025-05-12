#pragma once

#include "barc/chassis.hpp"

namespace barc {

void trackDistanceOverDefinedTime(Chassis &chassis, Odometry &odometry, int voltage, int ms);
void colorSortTest(Chassis &chassis);
void trackDistanceDriverControl(Chassis &chassis, Odometry &odometry, pros::Controller &controller);
void driveAroundField(Chassis &chassis, Odometry &odometry);
void basicMovement(Chassis &chassis, Odometry &odometry);
void turnToHeading(Chassis &chassis, Odometry &odometry);
void basicTurns(Chassis &chassis, Odometry &odometry);
void longMovement(Chassis &chassis, Odometry &odometry);
void driveDistance(Chassis &chassis, Odometry &odometry);
void climbTest(Chassis &chassis);

} // namespace barc