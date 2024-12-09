#include "barc/arm.hpp"
#include "barc/intake.hpp"

using namespace barc;

float armPosition[] = {
    2,    // IDLE_DOWN
    26.5, // LOADING
    149,  // SCORING_NEUTRAL
    240,  // SCORING_ALLIANCE
    100,  // IDLE_UP
    50,   // ABOVE_LOADING
};

Arm::Arm(pros::MotorGroup &motors, pros::Rotation &rotation, barc::Intake &intake)
    : motors(motors), rotation(rotation), intake(intake) {
  motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
  rotation.set_data_rate(5);
  rotation.set_position(0);
}

void Arm::setState(ArmState state) {
  if (!enabled)
    return;

  // run intake reverse when moving from loading position to any higher position
  if (this->state == LOADING && armPosition[state] > armPosition[this->state]) {
    intake.setDirection(REVERSE);
    pros::delay(40);
    intake.setDirection(STOPPED);
  }

  this->state = state;

  printf("Set arm state to %d\n", state);
}

ArmState Arm::getState() { return state; }

ArmState Arm::nextState() {
  switch (state) {
  case IDLE_DOWN:
    return LOADING;
  default:
    return SCORING_NEUTRAL;
  }
}

ArmState Arm::prevState() {
  switch (state) {
  case LOADING:
    return IDLE_DOWN;
  case IDLE_DOWN:
    return IDLE_DOWN;
  default:
    return LOADING;
  }
}

void Arm::setEnabled(bool enabled) { this->enabled = enabled; }

bool Arm::isEnabled() { return enabled; }

void Arm::setTaskEnabled(bool taskEnabled) { this->taskEnabled = taskEnabled; }

void Arm::moveArm() {
  if (!enabled)
    return;

  double currentPosition = rotation.get_position() / 100.0;
  double aimedPosition = armPosition[state];

  double diff = currentPosition - aimedPosition;
  double speed = -((diff / 60.0) * 127); // P loop

  if (std::abs(diff) > 0.5) {
    motors.move(speed);
  } else {
    motors.move(0);
  }
}

void Arm::move(std::int32_t voltage) { motors.move(voltage); }

void Arm::run() {
  if (armTask == nullptr) {
    armTask = new pros::Task{[&] {
      uint32_t last = pros::c::millis();
      while (true) {
        if (taskEnabled) {
          moveArm();
        }

        pros::c::task_delay_until(&last, 10);
      }
    }};
  }
}