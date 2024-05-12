#pragma once
#ifndef _GT_INTAKE_H_
#define _GT_INTAKE_H_
#include "main.h"

class Intake
{
    public:
        pros::Motor *intakeM;
        pros::Motor *intakeL;
        pros::Motor *intakeR;
        pros::Distance *distance;
        Intake(pros::Motor *intakeM);
        Intake(pros::Motor *intakeL, pros::Motor *intakeR);
        void initialize();
        void moveIntake(float milliVolts);
        static int controlIntakeTask();
};


#endif // _GT_INTAKE_H_