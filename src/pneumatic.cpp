#include "pneumatic.h"
#include "config.h"
#include "pros/misc.h"

int wingsClosed = 0;
/* pneumatic task controls all pneumatic mech */
int controlPneumaticTask(){
    int climbArmClosed = 0;
    bool climbLocked = true;
    
    climbArm.set_value(climbArmClosed);

    
    wingR.set_value(wingsClosed);
    wingL.set_value(wingsClosed);

    int climbLiftClosed = 0;
    rightClimbLift.set_value(climbLiftClosed);
    leftClimbLift.set_value(climbLiftClosed);

    while(1){
        if ((controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y))) {
            climbLiftClosed = ~climbLiftClosed;
            rightClimbLift.set_value(climbLiftClosed);
            leftClimbLift.set_value(climbLiftClosed);
            while ((controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y))) {
                pros::delay(20);
            }
        }

        /* CLOSE CLIMB AT 1:45*/
        // if (chassis.timeElapsed/1000 >= 104.25 && climbLocked) {
        //     climbLocked = false;
        //     rightClimbLift.set_value(0);
        //     leftClimbLift.set_value(0);
        // }

        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
            wingsClosed = ~wingsClosed;
            wingR.set_value(wingsClosed);
            wingL.set_value(wingsClosed);
            while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
                pros::delay(20);
            }
        }

        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            wingL.set_value(1);
            pros::delay(20);
        } 
        
        else {
            wingL.set_value(wingsClosed);
            pros::delay(20);
        }

        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
            wingR.set_value(1);
            pros::delay(20);
        } 

        else {
            wingR.set_value(wingsClosed);
            pros::delay(20);
        }

        // wingR.set_value(wingsClosed);
        // wingL.set_value(wingsClosed);
        
        pros::delay(20);
    }

    return 1;
}

int controlLeftWing() {
    while (1) {
        while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            wingL.set_value(1);
            pros::delay(20);
        }

        wingL.set_value(wingsClosed);
    }

    return (0);
}

int controlRightWing() {
    while (1) {
        while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
            wingR.set_value(1);
            pros::delay(20);
        }

        wingR.set_value(wingsClosed);
    }

    return (0);
}


void setWingsValue(int newVal) {
    wingsClosed = newVal;
}

int getWingsValue() {
    return wingsClosed;
}