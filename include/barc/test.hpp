#pragma once

#include "barc/chassis.hpp"

namespace barc {

void trackDistance(Chassis &chassis, Odometry &odometry, int voltage, int ms);
void colorSortTest(Chassis &chassis);
void distanceTrack(Chassis &chassis, Odometry &odometry, pros::Controller &controller);

} // namespace barc