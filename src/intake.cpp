#include "main.h"
#include "pros/distance.hpp"
#include "pros/motors.hpp"

Intake::Intake(pros::Motor *intakeM):
intakeM(intakeM)
{}

Intake::Intake(pros::Motor *intakeL, pros::Motor *intakeR):
intakeL(intakeL),
intakeR(intakeR)
{}

void Intake::initialize(){
    intakeM->set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
}

void Intake::moveIntake(float milliVolts) {
    intakeM->move_voltage(milliVolts);
}

int Intake::controlIntakeTask() {
    while (true) {
        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            intake.moveIntake(12000);
        }
        else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
            intake.moveIntake(-12000);
        }
        else {
            intake.moveIntake(0);
        }

        pros::delay(20);

    }
    return 1;
}

