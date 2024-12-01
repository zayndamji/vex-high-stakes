#pragma once

#include "pros/motor_group.hpp"
#include "pros/optical.hpp"

namespace barc {

class Intake {
  public:
    Intake(pros::MotorGroup& motors, pros::Optical& optical);
  
  private:
    pros::MotorGroup& motors;
    pros::Optical& optical;
};

}