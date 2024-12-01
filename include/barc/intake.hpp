#pragma once

#include "pros/motor_group.hpp"
#include "pros/optical.hpp"

namespace barc {

class Intake {
  public:
    Intake(pros::MotorGroup& motors, pros::Optical& optical);

    void setTaskEnabled(bool taskEnabled);
    void run();
  
  private:
    pros::MotorGroup& motors;
    pros::Optical& optical;

    bool taskEnabled;
    pros::Task* intakeTask = nullptr;
};

}