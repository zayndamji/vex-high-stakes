#include "main.h"

Catapult::Catapult(pros::Motor *cataM) :
cataM(cataM)
{}

void Catapult::initialize(){
    cataM->set_brake_mode(MOTOR_BRAKE_COAST);
    cataM->tare_position();
    printf("cata at INIT: %f\n", cataM->get_position() / 100.0);
}

void Catapult::controlAutoFire() {

    if (autoFire) {
        cataM->move_voltage(12000);
    } else {
        cataM->move_voltage(0);
    }
}

int Catapult::controlAutoFireTask() {
    while(true) {
        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_X)) {
            catapult.autoFire = !catapult.autoFire;
            catapult.controlAutoFire();
            while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_X))
            {
                pros::delay(20);
            }
        }
        pros::delay(20);            
    }
    return(1);
}
