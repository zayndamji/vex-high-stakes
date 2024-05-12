#pragma once
#ifndef _GT_CHASSIS_H_
#define _GT_CHASSIS_H_
#include "main.h"

enum chassisTypes {NO_TRACKER_NO_ODOM, NO_TRACKER_YES_ODOM, TANK_ONE_ROTATION, TANK_TWO_ROTATION, HOLONOMIC_TWO_ROTATION};

class Chassis
{
    private:
        float wheelDiameter;
        float wheelRatio;
        float gyroScale;
        float driveInchesToDegRatio;
        int threshold = 5;
        float forwardTrackerCenterDist;
        float forwardTrackerDiameter;
        float forwardTrackerInToDegRatio;
        float sidewaysTrackerCenterDist;
        float sidewaysTrackerDiameter;
        float sidewaysTrackerInToDegRatio;
    public:
        chassisTypes type = NO_TRACKER_NO_ODOM;
        pros::Motor_Group driveL;
        pros::Motor_Group driveR;

        float turnMaxVoltage;
        float turnKp;
        float turnKi;
        float turnKd;
        float turnStarti;

        float turnSettleError;
        float turnSettleTime;
        float turnTimeout;

        float driveMaxVoltage;
        float driveKp;
        float driveKi;
        float driveKd;
        float driveStarti;

        float driveSettleError;
        float driveSettleTime;
        float driveTimeout;

        float headingMaxVoltage;
        float headingKp;
        float headingKi;
        float headingKd;
        float headingStarti;

        float pivotMaxVoltage;
        float pivotKp;
        float pivotKi;
        float pivotKd;
        float pivotStarti;

        float pivotSettleError;
        float pivotSettleTime;
        float pivotTimeout;

        float desiredHeading;
        float timeElapsed;
        Odom odom;

        Chassis(enum::chassisTypes type, std::vector<pros::Motor> driveLArr, std::vector<pros::Motor> driveRArr, float wheelDiameter, float wheelRatio, float gyroScale, float forwardTrackerCenterDist, float forwardTrackerDiameter, float sidewaysTrackerCenterDist, float sidewaysTrackerDiameter);

        void setTurnConstants(float turnMaxVoltage, float turnKp, float turnKi, float turnKd, float turnStarti); 
        void setDriveConstants(float driveMaxVoltage, float driveKp, float driveKi, float driveKd, float driveStarti);
        void setHeadingConstants(float headingMaxVoltage, float headingKp, float headingKi, float headingKd, float headingStarti);
        void setPivotConstants(float pivotMaxVoltage, float pivotKp, float pivotKi, float pivotKd, float pivotStarti);

        void setTurnExitConditions(float turnSettleError, float turnSettleTime, float turnTimeout);
        void setDriveExitConditions(float driveSettleError, float driveSettleTime, float driveTimeout);
        void setPivotExitConditions(float pivotSettleError, float pivotSettleTime, float pivotTimeout);

        void imuLoadingDisplay(int iter);
        bool imuCalibrate(bool runLoadingAnimation);
        void initialize();
        
        float getAbsoluteHeading();
        float getAbsolutePitch();
        float getLeftPositionIn();
        float getRightPositionIn();
        
        void drive(float voltsLeft, float voltsRight);
        void driveVolt(float voltsLeft, float voltsRight);
        void driveMillivolt(float millivoltsLeft, float millivoltsRight);
        void driveVelocity(int velLeft, int velRight);
        void driveWithDistanceSensor(float volts, int distance);

        void tarePosition();
        void simpleDriveForward(int dist, float speed);
        void simpleDriveForward(int dist, float speed, double timeout);
        void simpleDriveBackward(int dist, float speed);
        void simpleDriveBackward(int dist, float speed, double timeout);

        void scoreTriball(float dist, float speed, float stopTime);


        void controlArcade();

        float getLeftDriveVelocity();
        float getRightDriveVelocity();
        void setBrakeMode(pros::motor_brake_mode_e_t motorBrakeMode);

        void driveDistance(float distance);
        void driveDistance(float distance, float heading);
        void driveDistance(float distance, float heading, float driveMaxVoltage, float headingMaxVoltage);
        void driveDistance(float distance, float heading, float driveMaxVoltage, float headingMaxVoltage, float driveSettleError, float driveSettleTime, float driveTimeout);
        void driveDistance(float distance, float heading, float driveMaxVoltage, float headingMaxVoltage, float driveSettleError, float driveSettleTime, float driveTimeout, float driveKp, float driveKi, float driveKd, float driveStarti, float headingKp, float headingKi, float headingKd, float headingStarti);

        void turnHeading(float angle);
        void turnHeading(float angle, float turnMaxVoltage);
        void turnHeading(float angle, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout);
        void turnHeading(float angle, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout, float turnKp, float turnKi, float turnKd, float turnStarti);

        void leftPivot(float angle);
        void leftPivot(float angle, float pivotMaxVoltage);
        void leftPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout);
        void leftPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout, float pivotKp, float pivotKi, float pivotKd, float pivotStarti);

        void rightPivot(float angle);
        void rightPivot(float angle, float pivotMaxVoltage);
        void rightPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout);
        void rightPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout, float pivotKp, float pivotKi, float pivotKd, float pivotStarti);

        float getForwardTrackerPos();
        float getSidewaysTrackerPos();
        void positionTrack();
        static int positionTrackTask();
        pros::Task odomTask = pros::Task([](){});

        void setHeading(float orientationDeg);
        void setCoords(float xPos, float yPos, float orientationDeg);
        float getXPos();
        float getYPos();

        void driveToPoint(float xPos, float yPos);
        void driveToPoint(float xPos, float yPos, float driveMaxVoltage, float headingMaxVoltage);
        void driveToPoint(float xPos, float yPos, float driveMaxVoltage, float headingMaxVoltage, float driveSettleError, float driveSettleTime, float driveTimeout);
        void driveToPoint(float xPos, float yPos, float driveMaxVoltage, float headingMaxVoltage, float driveSettleError, float driveSettleTime, float driveTimeout, float driveKp, float driveKi, float driveKd, float driveStarti, float headingKp, float headingKi, float headingKd, float headingStarti);

        void turnToPoint(float xPos, float yPos);
        void turnToPoint(float xPos, float yPos, float extraAngleDeg);
        void turnToPoint(float xPos, float yPos, float extraAngleDeg, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout);
        void turnToPoint(float xPos, float yPos, float extraAngleDeg, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout, float turnKp, float turnKi, float turnKd, float turnStarti);

        void pitchTrack();
        static int pitchTrackTask();
        pros::Task pitchTask = pros::Task([](){});

        static int timeTrack();
        pros::Task timeTask = pros::Task([](){});
};

#endif // _GT_CHASSIS_H_