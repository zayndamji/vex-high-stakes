#include "pros/motor_group.hpp"
#include "pros/rtos.hpp"

namespace barc {

class Chassis {
  public:
    Chassis(const std::initializer_list<std::int8_t> leftPorts,
            const std::initializer_list<std::int8_t> rightPorts,
            const pros::v5::MotorGears gearset,
            double trackWidth, double wheelDiameter, double rpm);
    pros::MotorGroup* getLeftMotors();
    pros::MotorGroup* getRightMotors();
  private:
    pros::MotorGroup leftMotors;
    pros::MotorGroup rightMotors;
    double trackWidth;
    double wheelDiameter;
    double rpm;
};

}