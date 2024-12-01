#pragma once

#include "pros/adi.hpp"
#include "pros/motor_group.hpp"
#include "pros/optical.hpp"

namespace barc {

class Intake {
  public:
    Intake(pros::MotorGroup& motors, pros::Optical& optical, pros::adi::Pneumatics& piston);

    void setState(int state);
    void move();

    void setColorSortEnabled(bool colorSortEnabled);
    void colorSort();

    void setTaskEnabled(bool taskEnabled);
    void run();
  
  private:
    pros::MotorGroup& motors;
    pros::Optical& optical;
    pros::adi::Pneumatics& piston;

    int state = 0;

    bool colorSortEnabled = false;

    bool taskEnabled = false;
    pros::Task* intakeTask = nullptr;
};

}