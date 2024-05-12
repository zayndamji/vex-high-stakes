#pragma once
#ifndef _GT_CATA_H_
#define _GT_CATA_H_
#include "main.h"

class Catapult
{
    private:
        bool autoFire = false;
        int cataMaxVoltage;
        float cataKp;
        float cataKi;
        float cataKd;
        float cataStarti;

        float cataSettleError;
        float cataSettleTime;
        float cataTimeout;

    public:
        pros::Motor *cataM;
        Catapult(pros::Motor *cataM);  
        void initialize();
        void controlAutoFire();
        static int controlAutoFireTask();
};


#endif // _GT_CATA_H_