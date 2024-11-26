#include "main.h"
#include "pros/rtos.h"
#include "pros/rtos.hpp"

int armPosition[] = { 
  2,   // IDLE_DOWN
  24,  // LOADING
  149, // SCORING_NEUTRAL
  240, // SCORING_ALLIANCE
  100, // IDLE_UP
};

Arm::Arm(std::int8_t motor_port,
         pros::MotorGears gearset,
         std::int8_t rotation_sensor_port) : Motor(motor_port, gearset, pros::MotorUnits::degrees),
                                             Rotation(rotation_sensor_port) {
  Motor::set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

  Rotation::set_data_rate(5);
	Rotation::set_position(0);

  pros::Task {[&]{
    while (true)  {
      if (taskEnabled) {
        moveArm();
      }

      pros::delay(20);
    }
  }};
}

void Arm::setState(ArmState state) {
  if (!enabled) return;
  
  // run intake reverse when moving from loading position to any higher position
  if (this->state == LOADING && armPosition[state] > armPosition[this->state]) {
    intake.move(-127);
    pros::delay(40);
    intake.move(0);
  }

  this->state = state;
}

ArmState Arm::getState() {
  return state;
}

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
    default:
      return LOADING;
  }
}

void Arm::setEnabled(bool enabled) {
  this->enabled = enabled;
}

bool Arm::isEnabled() {
  return enabled;
}

void Arm::enableTask() {
  taskEnabled = true;
}

void Arm::disableTask() {
  taskEnabled = false;
}

void Arm::moveArm() {
  if (!enabled) return;

  double currentPosition = Rotation::get_position() / 100.0;
  double aimedPosition = armPosition[state];

  double diff = currentPosition - aimedPosition;
  double speed = -((diff/30.0)*127); // P loop

  if (std::abs(diff) > 1) {
    move(speed);
  } else {
    move(0);
  }
}