#include "autons.h"
#include "chassis.h"
#include "config.h"
#include "pros/rtos.hpp"
#include "pneumatic.h"
std::uint32_t startTime;


void recordStartTime() {
    startTime = pros::millis();
}

void printTimeDiff(const char *marker) {
    printf("%s: time passed in ms %d\n", marker, pros::millis() - startTime);
}


void simpleDriveTest(){
    recordStartTime();
    printf("Auton started\n");
    printf("-------------------------\n");
    chassis.setCoords(0, 0, 0);
    printTimeDiff("COORD");

    chassis.simpleDriveBackward(6, 6, 1000);
    pros::delay(1000);
    chassis.simpleDriveForward(6,6,1000);
}

/*
* turn test for drivebases
*/
void turnTest() {

    for (size_t i = 0; i < 10; i++)
    {
        recordStartTime();
        chassis.turnHeading(120);
        chassis.turnHeading(240);
        chassis.turnHeading(0);
        printTimeDiff("TEST");
    }
}

/*
* figure eight test for drivebases
*/
void figureEightTest() {
    for (size_t i = 0; i < 3; i++)
    {
        recordStartTime();
        chassis.driveDistance(36);
        chassis.turnHeading(90);
        chassis.driveDistance(9);
        chassis.turnHeading(180);
        chassis.driveDistance(18);
        chassis.turnHeading(270);
        chassis.driveDistance(18);
        chassis.turnHeading(180);
        chassis.driveDistance(18);
        chassis.turnHeading(90);
        chassis.driveDistance(9);
        chassis.turnHeading(0);
        printTimeDiff("TEST");
    }

}