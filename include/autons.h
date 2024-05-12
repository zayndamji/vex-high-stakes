#ifndef _GT_AUTONS_H_
#define _GT_AUTONS_H_

#include "main.h"

// tests
void simpleDriveTest();
void turnTest();
void figureEightTest();
void inertialTest();


// qualification autons
void closeSideQual();
void closeSideSafeQual();
void closeSideAltQual();
void farSimple();
void farSideQual();
void farSideTouchQual();

// elimination autons
void closeSideElim();
void closeSideStealElim();
void closeSideStealBowl();
void farSide6BallElim();
void farSideStealElim();
void farSideRush();

//#define ELIM_AUTONS "Close", "6Ball", "Rush" // Order -1, -2, -3

void startSkillsMacro();
int startSkills();
void skills();
void skills2();
void skills3();

int intakeTriball();
int closeWing();
int outtakeTriball();
int lowerIntake();

#endif // _GT_AUTONS_H_