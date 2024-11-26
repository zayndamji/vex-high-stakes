#pragma once

#include "api.h"

enum ArmState {
  IDLE_DOWN = 0,
  LOADING,
  SCORING_NEUTRAL,
  SCORING_ALLIANCE,
  IDLE_UP
};

class Arm : public pros::Motor, pros::Rotation {
  public:
    Arm(std::int8_t motor_port = 0,
        pros::MotorGears gearset = pros::MotorGears::invalid,
        std::int8_t rotation_sensor_port = 0);

    void setState(ArmState state);
    ArmState getState();
    ArmState nextState();
    ArmState prevState();

    void setEnabled(bool enabled);
    bool isEnabled();

    void enableTask();
    void disableTask();

    void moveArm();
  
  private:
    ArmState state = IDLE_DOWN;
    bool enabled = true;
    volatile bool taskEnabled = false;
};