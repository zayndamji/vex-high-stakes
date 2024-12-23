#pragma once

#include "pros/adi.hpp"
#include "pros/motor_group.hpp"
#include "pros/optical.hpp"

namespace barc {

enum AllianceColor { NONE = 0, RED, BLUE };

enum IntakeDirection { STOPPED = 0, FORWARDS, REVERSE };

class Intake {
public:
  Intake(pros::MotorGroup &motors, pros::Optical &optical, pros::adi::Pneumatics &piston,
         AllianceColor color);

  void setDirection(IntakeDirection direction);
  void move();

  void setColorSortEnabled(bool colorSortEnabled);
  void colorSort();
  AllianceColor get_current_color();

  void setTaskEnabled(bool taskEnabled);
  bool getTaskEnabled();
  void run();

private:
  pros::MotorGroup &motors;
  pros::Optical &optical;
  pros::adi::Pneumatics &piston;
  AllianceColor color;

  IntakeDirection direction = STOPPED;

  bool colorSortEnabled = false;

  bool taskEnabled = false;
  pros::Task *intakeTask = nullptr;
};

} // namespace barc