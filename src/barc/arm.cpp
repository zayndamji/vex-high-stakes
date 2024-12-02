#include "barc/arm.hpp"

using namespace barc;

Arm::Arm(pros::MotorGroup &motors, pros::Rotation &rotation)
    : motors(motors), rotation(rotation) {}