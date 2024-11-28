#pragma once

namespace barc {

class PID {
  public:
    PID(float kP, float kI, float kD);
    float update(float error);
    void reset();

  private:
    const float kP;
    const float kI;
    const float kD;

    float integral = 0;
    float prevError = 0;
};

}