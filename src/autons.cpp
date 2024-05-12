#include "autons.h"
#include "chassis.h"
#include "config.h"
#include "pros/rtos.hpp"
#include "intake.h"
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

/*
* turn test for drivebases
*/
void inertialTest() {
    printf("Testing IMU\n");
    printf("-------------------------\n");
    chassis.setCoords(0, 0, 0);
    double currHeading = inertial.get_heading();
    printf("IMU init heading: %f degrees\n", currHeading);

    int turnDegrees = 180*7;

    for (size_t i = 0; i < 5; i++)
    {
        cataMotor.move_relative(turnDegrees,120);
        pros::delay(2500);
        currHeading = inertial.get_heading();
        printf("IMU get heading: %f degrees\n", currHeading);

        cataMotor.move_relative(-turnDegrees,120);
        pros::delay(2500);
        currHeading = inertial.get_heading();
        printf("IMU get heading: %f degrees\n", currHeading);
    }
}

void closeSideSafeQual() {
    chassis.setCoords(0, 0, 0);
    // pros::Task dropIntake(lowerIntake);
    // pros::delay(1000);
    intake.moveIntake(12000);
    pros::delay(1000);

    // get triball out of corner 
    chassis.driveDistance(11);
    wingL.set_value(1);
    chassis.driveDistance(-5.5); // was -7
    pros::delay(500);
    chassis.leftPivot(-30);
    pros::delay(500);
    wingL.set_value(0);
    wingR.set_value(1);

    // go towards pole and touch
    chassis.driveDistance(-10);
    wingR.set_value(0);
    pros::delay(100);
    chassis.turnHeading(180);
    chassis.driveDistance(2);
    chassis.turnHeading(140);
    intake.moveIntake(-12000);
    // chassis.leftPivot(-35); // was -50
    // chassis.turnHeading(140); // was 135
    // chassis.driveDistance(12, 140);
    // intake.moveIntake(-12000);
    chassis.driveWithDistanceSensor(2, 112);
}

/*
* QUAL: FAR SIDE
* scores colored triball + 3 others (if still available)
* and touches pole 
*/
void farSideTouchQual(){
    recordStartTime();
    chassis.setCoords(0, 0, 0);
    pros::Task dropIntake(lowerIntake);

    /*
    SCORE PRELOAD
        - drive towards goal close side
        - turn towards goal
        - outtake and drive into goal
    */
    chassis.driveDistance(30, 0, chassis.driveMaxVoltage, 3);
    chassis.turnHeading(90);
    intakeMotor.move_voltage(-12000);
    pros::delay(200);
    chassis.simpleDriveForward(10,6); // was 9
    printTimeDiff("PRELOAD");

    /*
    INTAKE MIDDLE BARRIER TRIBALL AND SCORE MIDDLE TRIBALL
        - drive out of goal
        - turn to triball
        - drive and intake triball
        - turn to goal
        - score triball
    */
    chassis.driveDistance(-15, 0); // was 23, 24
    intakeMotor.move_voltage(0);
    chassis.turnHeading(-50);
    chassis.driveDistance(14);
    pros::Task intakeMiddleBarrierTriball(intakeTriball);
    chassis.rightPivot(-85);
    wingR.set_value(1);
    wingL.set_value(1);
    chassis.driveDistance(-26, chassis.desiredHeading, 9, 6, 1.5, 50, 1500);
    printTimeDiff("MIDDLE");

    /*
    POSITION INTAKED TRIBALL
        - drive out of goal
        - turn to triball
        - drive and intake triball
        - turn to goal
        - score triball
    */

    wingR.set_value(0);
    wingL.set_value(0);
    pros::delay(200);
    chassis.simpleDriveForward(3,6);
    chassis.turnHeading(90);
    intake.moveIntake(-12000);
    pros::delay(300);
    chassis.simpleDriveForward(13,6); // was 10, 11, 12
    // intakeMotor.move_voltage(0);

    printTimeDiff("MIDDLE2");

    chassis.simpleDriveBackward(4,6); // was 2, 3
    chassis.turnHeading(-140);
    chassis.driveDistance(17);
    pros::Task intakeBarrierTriball(intakeTriball);
    chassis.leftPivot(-95);

    chassis.leftPivot(-120);
    chassis.driveDistance(-17);

    printTimeDiff("MIDDLE2");
    chassis.turnHeading(90);
    intake.moveIntake(-12000);
    pros::delay(300);
    // intakeMotor.move_voltage(0);
    chassis.simpleDriveForward(10,10); // was 8, 9
    chassis.driveDistance(-30.5); // was 27.5, 29.5
    chassis.turnHeading(7); // was 4
    chassis.driveDistance(-31); // was 24.5, 29.5, 30
    wingL.set_value(1);
    pros::delay(300);
    // chassis.turnHeading(-20);

    printTimeDiff("END");
}

/* ELIM: CLOSE SIDE STEAL
* steals the middle triball, pushes neutral and intaked ball to other side via alley
* picks up preload and pushes neutral triball to other side
* goes to match load station, ready to bowl 
*/
void closeSideStealBowl() {
    // X, Y, Deg
    recordStartTime();
    // we start with a +25 angle to the goal
    chassis.setCoords(0, 0, 0);
    pros::Task dropIntake(lowerIntake);

    // drive to intake middle triball
    chassis.driveDistance(32, 0, 12, chassis.headingMaxVoltage); // was 36
    pros::Task getMiddleCenterTriball(intakeTriball);
    chassis.driveDistance(4);
	pros::delay(300);
    printTimeDiff("MIDDLE");
    // chassis.driveDistance(-3.5);
    intake.moveIntake(0);

    // outtake and deposit triball next to short barrier
    chassis.turnHeading(135);
    intake.moveIntake(-12000 * 0.75);
    chassis.driveDistance(12);
    pros::delay(400);

    // intake top middle triball 
    chassis.turnHeading(27);
    intake.moveIntake(12000);
    chassis.driveDistance(11.5);

    // back up and go to push triballs over to alley
    chassis.driveDistance(-7);
    chassis.turnHeading(135);
    intake.moveIntake(-12000);
    pros::delay(250);
    chassis.driveDistance(21, 160);

    // second shove for pushing triballs over alley
    chassis.driveDistance(-8);
    chassis.driveDistance(9.25);

    // drive to match laod bar
    chassis.driveDistance(-8);
    intake.moveIntake(0); // stop intaking triball 
    chassis.turnHeading(-125);
    chassis.driveDistance(34); // was 33
    chassis.leftPivot(-50);
    // chassis.turnHeading(-35);

    // knock out triball out of match load zone 
    wingL.set_value(1);
    wingR.set_value(1);
    chassis.driveDistance(-8);
    chassis.leftPivot(-90);

    // push all riballs towards alley
    wingL.set_value(0);
    chassis.driveDistance(-10);
    chassis.driveDistance(5);

    // turn so intake faces alley and push triballs to other side
    wingR.set_value(0);
    chassis.turnHeading(100);
    intake.moveIntake(-12000);
    chassis.driveDistance(12);
    chassis.turnHeading(80);
    chassis.driveDistance(12);
    chassis.driveWithDistanceSensor(2, 112);

}

/* ELIM: CLOSE SIDE STEAL 
* steals the middle triball, outtakes on the other side of the goal
* scores preload into goal, then sweeps and pushes triball to other side (near the pole) 
*/
void closeSideStealElim() {
    // X, Y, Deg
    recordStartTime();
    pros::Task dropIntake(lowerIntake);
    // we start with a +25 angle to the goal
    chassis.setCoords(0, 0, 0);

    // drive to intake middle triball
    chassis.driveDistance(38);
    pros::Task getMiddleCenterTriball(intakeTriball);
    chassis.driveDistance(4);
	pros::delay(300);
    printTimeDiff("MIDDLE");

    // drive back, turn and outtake on other side
    chassis.driveDistance(-4);
    chassis.turnHeading(80);
    // chassis.simpleDriveForward(28,6);
    chassis.driveDistance(4);
    intakeMotor.move_velocity(-12000);
    chassis.driveDistance(14);
    printTimeDiff("DROP");

    // we aligned against the barrier, this should be true 90 degrees
    inertial.set_heading(90);

    // drive back and intake preload
    chassis.driveDistance(-12);
    chassis.turnHeading(-155);
    intake.moveIntake(0);
    chassis.driveDistance(26);
    intake.moveIntake(12000);
    chassis.driveDistance(7);
    printTimeDiff("LOAD PRELOAD");

    // score preload into close goal side
    chassis.turnHeading(-55);
    chassis.driveDistance(17);
    chassis.turnHeading(0);
    intakeMotor.move_velocity(-9000);
    pros::delay(400);
    intakeMotor.move_velocity(0);
    chassis.driveDistance(-5.5);
    chassis.turnHeading(170);
    chassis.simpleDriveBackward(8,10);
    printTimeDiff("SCORED PRELOAD");

    // //get matchload
    chassis.driveDistance(4,180);
    chassis.turnHeading(0);
    chassis.driveDistance(-3);
    chassis.turnHeading(-37);
    wingL.set_value(1);
    chassis.driveDistance(-8);
    chassis.turnHeading(-90);
    wingL.set_value(0);
    pros::delay(200);
    chassis.turnHeading(-65);
    chassis.driveDistance(-14);
    chassis.turnHeading(-90);
    printTimeDiff("GOT MATCHLOAD");

    //shove through alley
    chassis.driveDistance(-22);
    chassis.driveDistance(20);
    chassis.turnHeading(0);
    chassis.driveDistance(36);

    printTimeDiff("END");
}

/* ELIM: 6 BALL FAR SIDE
* gets neutral triball, sweeps match load and scores those 2 + colored ball 
* gets the rest of the triballs on the field, if available
* GUARUNTEED 4 TRIBALLS 
*/
void farSide6BallElim() {
    recordStartTime();
    chassis.setCoords(0, 0, 0);

    // intake neutral
    intakeMotor.move_velocity(12000);
    pros::delay(350);
    chassis.driveDistance(3);
    pros::delay(200);
    printTimeDiff("NEUTRAL");

    // drive to knock matchload
    chassis.driveDistance(-26.5);
    intakeMotor.move_velocity(0);
    chassis.leftPivot(-45);
    wingL.set_value(1);
    wingR.set_value(1);
    chassis.driveDistance(-9);
    chassis.leftPivot(-60);
    wingL.set_value(0);
    printTimeDiff("MATCHLOAD");

    // score matchload and preload
    chassis.turnHeading(-45);
    chassis.driveDistance(-6.5);
    chassis.turnHeading(-80);
    intake.moveIntake(9000);
    chassis.simpleDriveBackward(10,12, 1000);
    wingR.set_value(0);

    // score neutral
    chassis.driveDistance(6);
    chassis.turnHeading(100);
    intake.moveIntake(-12000);
    pros::delay(300);
    chassis.simpleDriveForward(12,8, 1000); // was 11.5
    chassis.driveDistance(-6); // was 4
    printTimeDiff("SCORE NEUTRAL");

    // drive to intake close-pipe triball
    chassis.turnHeading(0);
    chassis.driveDistance(6);
    chassis.turnHeading(18); // was 18
    intakeMotor.move_velocity(12000);
    chassis.driveDistance(33); // was 36
    pros::delay(200);
    intakeMotor.move_velocity(0);
    printTimeDiff("INTAKE CLOSE TRIBALL");

    //position triball in front of goal
    chassis.turnHeading(159);
    intake.moveIntake(-12000 * 0.65);
    pros::delay(100);
    chassis.driveDistance(11);
    printTimeDiff("MIDDLE2");

    //intake middle barrier triball
    chassis.turnHeading(45); // was 47
    chassis.driveDistance(15.5); // was 15
    intake.moveIntake(12000);
    chassis.rightPivot(8, chassis.pivotMaxVoltage, chassis.pivotSettleError, chassis.pivotSettleTime, 1000);

    //score with back wings
    wingL.set_value(1);
    wingR.set_value(1);
    chassis.driveDistance(-25, 0);
    chassis.driveDistance(8);
    wingL.set_value(0);
    wingR.set_value(0);

    //score triball in intake
    chassis.turnHeading(180);
    intake.moveIntake(-12000);
    // chassis.driveDistance(12.5); // was 10, 13
    chassis.simpleDriveForward(14, 12);
    chassis.driveDistance(-9); // was -6
    intake.moveIntake(0);
    printTimeDiff("END");
}
/* ELIM: FAR SIDE RUSH
* rushes the middle triball by knocking it away w/ wing
* then goes to score the rest of the triballs 
*/
void farSideRush() {
    // starting auton code
    recordStartTime();
    chassis.setCoords(0, 0, 0); // start pointing to middle triball
    pros::Task dropIntake(lowerIntake);

    // rush top middle triball
    chassis.driveDistance(46); // was 49
    pros::Task closeWingR(closeWing);
    pros::Task intakeBarrierTriball(intakeTriball);
    chassis.rightPivot(318); // was 315
    wingR.set_value(0);
    printTimeDiff("INTAKE MIDDLE");

    // get out of neutral zone
    chassis.driveDistance(-16, 0);

    // drive to goal and score
    chassis.turnHeading(120); // was 127
    intake.moveIntake(-12000);
    chassis.driveDistance(12); // was 10
    pros::delay(150);
    chassis.driveDistance(-6);

    // drive to top left triball 
    chassis.turnHeading(-85);
    intake.moveIntake(12000);
    chassis.driveDistance(19); // was 19
    pros::Task intakeTopTriball(intakeTriball);

    // drive back to goal and score
    chassis.driveDistance(-21, -115); // was 21
    chassis.turnHeading(120);
    intake.moveIntake(-12000);
    chassis.driveDistance(11.5); // was 6
    chassis.driveDistance(-5.5); // was 6
    intake.moveIntake(0);

    // drive to alley
    chassis.turnHeading(-153);
    chassis.driveDistance(39.5);
    chassis.turnHeading(-61); // your -90 angle

    // get the matchload and preload
    chassis.driveDistance(-5);
    intakeMotor.move_velocity(0);
    chassis.leftPivot(-90);
    wingL.set_value(1);
    wingR.set_value(1);
    chassis.driveDistance(-9);
    chassis.leftPivot(-120);
    wingL.set_value(0);
    chassis.turnHeading(-100);
    chassis.driveDistance(-4);
    chassis.turnHeading(-140);

    // score matchload and preload
    chassis.simpleDriveBackward(10, 10);

    // drive to center of field *EXPERIMENTAL*
    chassis.driveDistance(5);
    chassis.driveDistance(15, 305);
    printTimeDiff("END");
}

bool actionDone = false;

void startSkillsMacro() {
    pros::Task startTask(startSkills);

    while (!actionDone) {
        if (controller.get_analog(ANALOG_LEFT_Y) > 15 || controller.get_analog(ANALOG_LEFT_Y) > 15) {
            cataMotor.move_voltage(0);
            printf("STOP MACRO\n");
	        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
            startTask.remove();
            return;
        }

        pros::delay(20);
    }
}

int startSkills() {
    printf("macrco called\n");
    chassis.setCoords(0, 0, 0);
    recordStartTime();

    // score preloads
    chassis.driveDistance(-25, 46);
    pros::delay(500);
    printTimeDiff("SCORED PRELOADS");

    // drive towards matchlaod bar
    chassis.driveDistance(12);
    chassis.turnHeading(-62);
    wingR.set_value(1);
    chassis.driveDistance(-3);

     printTimeDiff("START MATCHLOADING");
    // start shooting
    double preShootHeading = inertial.get_heading();
    cataMotor.move_voltage(12000);

    printf("macrco done\n");
    // setWingsValue(1);
    // wingR.set_value(1);
    // wingL.set_value(1);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    actionDone = true;
    return 1;
}

void skills2() {
    chassis.setCoords(0, 0, 0);
    recordStartTime();

    // score preloads
    chassis.driveDistance(-25, 46);
    pros::delay(500);
    printTimeDiff("SCORED PRELOADS");

    // drive towards matchlaod bar
    chassis.driveDistance(12);
    chassis.turnHeading(-62);
    wingR.set_value(1);
    chassis.driveDistance(-3);

     printTimeDiff("START MATCHLOADING");
    // start shooting
    double preShootHeading = inertial.get_heading();
    cataMotor.move_voltage(12000);
    while (pros::millis() < (startTime + 22000) ) // was 22000
    {
        cataMotor.move_voltage(12000);
        // shooting
    }
    printTimeDiff("FINISHED MATCHLOADING");
    // Continue running this loop as long as the cata above target position
    cataMotor.move_voltage(0);
    pros::delay(100); // delay to let CATA settle
    inertial.set_heading(preShootHeading);
    printTimeDiff("RESET HEADING");
    wingR.set_value(0);

    // navigate and drive through alley 
    chassis.driveDistance(3);
    chassis.turnHeading(180);
    chassis.driveDistance(-24);
    chassis.turnHeading(137);
    chassis.driveDistance(-60, 135);

    // right push
    wingR.set_value(1);
    chassis.leftPivot(90);
   wingL.set_value(1);
    chassis.driveDistance(-26, 47, 12, 3);
    wingR.set_value(0);
    wingL.set_value(0);
    chassis.simpleDriveForward(6, 8);
    chassis.simpleDriveBackward(10, 12, 1000);

    // navigate to right-middle push
    chassis.driveDistance(4);
    chassis.turnHeading(145);
    chassis.driveDistance(37);

    // turn and score right-middle push
    chassis.turnHeading(107);
    wingL.set_value(1);
    wingR.set_value(1);
    chassis.driveDistance(-23);
    chassis.simpleDriveBackward(5, 8, 1000);
    chassis.simpleDriveForward(4, 8, 1000);
    chassis.simpleDriveBackward(5, 8, 1000);

    // navigate to middle push
    wingL.set_value(0);
    wingR.set_value(0);
    chassis.driveDistance(22.5); // was 25
    chassis.turnHeading(30);
    chassis.driveDistance(-13.5, 45, chassis.driveMaxVoltage, 12);

    // turn and score middle push
    wingR.set_value(1);
    chassis.rightPivot(135);
    wingL.set_value(1);
    chassis.driveDistance(-15);
    chassis.simpleDriveBackward(5, 8, 1000);
    chassis.simpleDriveForward(3, 8, 1000);
    chassis.simpleDriveBackward(5, 8, 1000);

     // naviagate to left-middle push 
    wingL.set_value(0);
    wingR.set_value(0);
    chassis.driveDistance(21); // was 25
    chassis.turnHeading(45);
    chassis.driveDistance(-15);

    // turn and score left-middle push
    chassis.turnHeading(150);
    wingL.set_value(1);
    wingR.set_value(1);
    chassis.driveDistance(-15);
    chassis.simpleDriveBackward(5, 8, 1000);
    chassis.simpleDriveForward(3, 8, 1000);
    chassis.simpleDriveBackward(5, 8, 1000);

    // drive to left short barrier
    wingL.set_value(0);
    wingR.set_value(0);
    chassis.driveDistance(18);
    chassis.leftPivot(225);
    chassis.driveDistance(10);

    // push triballs to left edge of goal
    chassis.turnHeading(-45);
    chassis.driveDistance(20, -50);

    // navigate to left side push
    chassis.turnHeading(225);
    chassis.driveDistance(13);
    chassis.rightPivot(180);
    chassis.driveDistance(10, 130, chassis.driveMaxVoltage, 8);

    // score left push 
    chassis.driveDistance(-12, 135);
    // wingR.set_value(1);
    chassis.driveDistance(-32, 215, chassis.driveMaxVoltage, 7.5);
    wingL.set_value(1);
    chassis.simpleDriveBackward(8, 12, 1000);
    chassis.simpleDriveForward(4, 8, 1000);
    chassis.turnHeading(215);
    chassis.simpleDriveBackward(10, 12, 1000);
    printTimeDiff("LEFT PUSH");

    // navigate to middle for last push 
    // chassis.simpleDriveForward(8, 8, 1000);
    chassis.rightPivot(135);
    chassis.driveDistance(24);
    chassis.turnHeading(-45);
    chassis.driveDistance(-50);

    // middle last push
    wingL.set_value(1);
    chassis.leftPivot(135);
    wingR.set_value(1);
    chassis.driveDistance(-20);
    chassis.simpleDriveBackward(8, 12, 1000);
    chassis.simpleDriveForward(8, 8, 1000);
    chassis.simpleDriveBackward(10, 8, 1000);
    printTimeDiff("END");

    // // do second left push 
    // chassis.rightPivot(165);
    // chassis.driveDistance(-25, 215, chassis.driveMaxVoltage, 4);
    // wingL.set_value(1);
    // chassis.simpleDriveBackward(5, 8, 1000);
    // chassis.simpleDriveForward(3, 8, 1000);
    // chassis.simpleDriveBackward(5, 8, 1000);

}

// VARIOUS HELPER TASKS FOR AUTONS ///

int intakeTriball() {
    float startTime = pros::millis();
    intake.moveIntake(12000);
    float currTime = startTime;

    while (currTime - startTime < 1000) {

        float currTime = pros::millis();

        pros::delay(20);
    }

    intake.moveIntake(0);
    return 1;

}

int lowerIntake() {
    intake.moveIntake(12000);
    pros::delay(500);
    intake.moveIntake(0);
    return 1;
}

int closeWing() {
    pros::delay(100);
    wingR.set_value(1);
    pros::delay(170);
    wingR.set_value(0);
    return 1;
}

int outtakeTriball() {
    pros::delay(100);
    intake.moveIntake(-12000);
    return 1;

}
