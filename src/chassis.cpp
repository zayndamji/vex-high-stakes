#include "main.h"
#include "pros/rtos.hpp"

Chassis::Chassis(enum::chassisTypes type, std::vector<pros::Motor> driveLArr, std::vector<pros::Motor> driveRArr, 
            float wheelDiameter, float wheelRatio, float gyroScale, float forwardTrackerCenterDist, float forwardTrackerDiameter, 
            float sidewaysTrackerCenterDist, float sidewaysTrackerDiameter) :
    type(type),
    driveL(driveLArr.at(0)),
    driveR(driveRArr.at(0)),
    wheelDiameter(wheelDiameter),
    wheelRatio(wheelRatio),
    gyroScale(gyroScale),
    driveInchesToDegRatio(wheelRatio/360.0*M_PI*wheelDiameter),
    forwardTrackerCenterDist(forwardTrackerCenterDist),
    forwardTrackerDiameter(forwardTrackerDiameter),
    forwardTrackerInToDegRatio(M_PI*forwardTrackerDiameter/360.0),
    sidewaysTrackerCenterDist(sidewaysTrackerCenterDist),
    sidewaysTrackerDiameter(sidewaysTrackerDiameter),
    sidewaysTrackerInToDegRatio(M_PI*sidewaysTrackerDiameter/360.0)
    {
        for (int i = 1; i < driveLArr.size(); i++) {
            driveL.append(driveLArr.at(i));
        }
        for (int i = 1; i < driveRArr.size(); i++) {
            driveR.append(driveRArr.at(i));
        }
        
        timeElapsed = 0;
        if (type != NO_TRACKER_NO_ODOM){
            if (type == NO_TRACKER_YES_ODOM || type == TANK_ONE_ROTATION){
                odom.setPhysicalDist(forwardTrackerCenterDist, 0);
            } else {
                odom.setPhysicalDist(forwardTrackerCenterDist, sidewaysTrackerCenterDist);
            }
        }
    }

void Chassis::setTurnConstants(float turnMaxVoltage, float turnKp, float turnKi, float turnKd, float turnStarti){
    this->turnMaxVoltage = turnMaxVoltage;
    this->turnKp = turnKp;
    this->turnKi = turnKi;
    this->turnKd = turnKd;
    this->turnStarti = turnStarti;
} 

void Chassis::setDriveConstants(float driveMaxVoltage, float driveKp, float driveKi, float driveKd, float driveStarti){
    this->driveMaxVoltage = driveMaxVoltage;
    this->driveKp = driveKp;
    this->driveKi = driveKi;
    this->driveKd = driveKd;
    this->driveStarti = driveStarti;
}
void Chassis::setHeadingConstants(float headingMaxVoltage, float headingKp, float headingKi, float headingKd, float headingStarti){
    this->headingMaxVoltage = headingMaxVoltage;
    this->headingKp = headingKp;
    this->headingKi = headingKi;
    this->headingKd = headingKd;
    this->headingStarti = headingStarti;
}
void Chassis::setPivotConstants(float pivotMaxVoltage, float pivotKp, float pivotKi, float pivotKd, float pivotStarti){
    this->pivotMaxVoltage = pivotMaxVoltage;
    this->pivotKp = pivotKp;
    this->pivotKi = pivotKi;
    this->pivotKd = pivotKd;
    this->pivotStarti = pivotStarti;
}

void Chassis::setTurnExitConditions(float turnSettleError, float turnSettleTime, float turnTimeout){
    this->turnSettleError = turnSettleError;
    this->turnSettleTime = turnSettleTime;
    this->turnTimeout = turnTimeout;
}
void Chassis::setDriveExitConditions(float driveSettleError, float driveSettleTime, float driveTimeout){
    this->driveSettleError = driveSettleError;
    this->driveSettleTime = driveSettleTime;
    this->driveTimeout = driveTimeout;
}
void Chassis::setPivotExitConditions(float pivotSettleError, float pivotSettleTime, float pivotTimeout){
    this->pivotSettleError = pivotSettleError;
    this->pivotSettleTime = pivotSettleTime;
    this->pivotTimeout = pivotTimeout;
}

void Chassis::initialize(){
    imuCalibrate(true);
}

float Chassis::getAbsoluteHeading(){
    return(reduce0to360(inertial.get_heading()*360.0/gyroScale));
}

float Chassis::getAbsolutePitch(){
    return(inertial.get_roll());
}

float Chassis::getLeftPositionIn(){
    return(driveL.get_position_all()[0]*driveInchesToDegRatio);
}

float Chassis::getRightPositionIn(){
    return(driveR.get_position_all()[0]*driveInchesToDegRatio);
}

void Chassis::drive(float voltsLeft, float voltsRight){
    driveL.move(voltsLeft);
    driveR.move(voltsRight);
}

void Chassis::driveVolt(float voltsLeft, float voltsRight){
    driveL.move_voltage(voltsLeft*1000);
    driveR.move_voltage(voltsRight*1000);
}

void Chassis::driveMillivolt(float millvoltsLeft, float millivoltsRight){
    driveL.move_voltage(millvoltsLeft);
    driveR.move_voltage(millivoltsRight);
}

void Chassis::driveVelocity(int velLeft, int velRight){
    driveL.move_velocity(velLeft);
    driveR.move_velocity(velRight);
}

float Chassis::getLeftDriveVelocity(){
    std::vector<double> leftVels = driveL.get_actual_velocity_all();
    float leftDriveVel = 0.0;

    for (auto i : leftVels){
        leftDriveVel += i;
    }

    return leftDriveVel/sizeof(leftVels);
}

float Chassis::getRightDriveVelocity(){
    std::vector<double> rightVels = driveR.get_actual_velocity_all();
    float rightDriveVel = 0.0;

    for (auto i : rightVels){
        rightDriveVel += i;
    }

    return rightDriveVel/sizeof(rightVels);
}

void Chassis::setBrakeMode(pros::motor_brake_mode_e_t motorBrakeMode){
    driveL.set_brake_mode_all(motorBrakeMode);
    driveR.set_brake_mode_all(motorBrakeMode);
}

void Chassis::controlArcade(){
    float leftStickFB = deadzone(controller.get_analog(ANALOG_LEFT_Y) * 100.0/127.0, threshold);
    float leftStickLR = deadzone(controller.get_analog(ANALOG_LEFT_X) * 100.0/127.0, threshold);

    float leftSpeed = leftStickFB + leftStickLR;
    float rightSpeed = leftStickFB - leftStickLR;

    // float rightDrvVel = getRightDriveVelocity();
    // float leftDrvVel = getLeftDriveVelocity();

    driveMillivolt(toMiliVolt(leftSpeed),toMiliVolt(rightSpeed));

    // bool isDrive = leftDrvVel != leftSpeed != rightDrvVel != rightSpeed != 0;

    // if (isDrive) {
    //     driveMillivolt(toMiliVolt(leftSpeed),toMiliVolt(rightSpeed));
    // }

    // if (fabs(leftDrvVel) + fabs(rightDrvVel) <= 5 
    //             && (leftStickFB + leftStickLR) == 0) {
    //     setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
    //     driveVelocity(0,0);
    // }
    //  else if (fabs(leftStickLR) > 0 
    //             || fabs(leftStickFB) > 0) {
    //     setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    // }
}

void Chassis::driveDistance(float distance){
    driveDistance(distance, desiredHeading, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveDistance(float distance, float heading){
    driveDistance(distance, heading, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveDistance(float distance, float heading, float driveMaxVoltage, float headingMaxVoltage){
    driveDistance(distance, heading, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveDistance(float distance, float heading, float driveMaxVoltage, float headingMaxVoltage, 
        float driveSettleError, float driveSettleTime, float driveTimeout) {
    driveDistance(distance, heading, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveDistance(float distance, float heading, float driveMaxVoltage, float headingMaxVoltage, 
        float driveSettleError, float driveSettleTime, float driveTimeout, 
        float driveKp, float driveKi, float driveKd, float driveStarti, 
        float headingKp, float headingKi, float headingKd, float headingStarti){
    desiredHeading = heading;
    PID drivePID(distance, driveKp, driveKi, driveKd, driveStarti, driveSettleError, driveSettleTime, driveTimeout);
    PID headingPID(reduceNegative180to180(heading - getAbsoluteHeading()), headingKp, headingKi, headingKd, headingStarti);
    float startAvgPosition = (getLeftPositionIn()+getRightPositionIn())/2.0;
    // Rather than resetting the drive position , this function just notes what the drive position started at
    // and determines error relative to that value.
    float avgPos = startAvgPosition;
    while(drivePID.isSettled() == false){
        avgPos = (getLeftPositionIn()+getRightPositionIn())/2.0;
        float driveError = distance+startAvgPosition-avgPos;
        float headingError = reduceNegative180to180(heading - getAbsoluteHeading());
        // Just like for turns, reducing from -180 to 180 degrees ensures that the robot takes the 
        // quickest path to the desired heading.
        float driveOutput = drivePID.compute(driveError);
        float headingOutput = headingPID.compute(headingError);

        driveOutput = clamp(driveOutput, -driveMaxVoltage, driveMaxVoltage);
        headingOutput = clamp(headingOutput, -headingMaxVoltage, headingMaxVoltage);

        driveVolt(driveOutput+headingOutput, driveOutput-headingOutput);
        pros::Task::delay(10);
    }
    driveVolt(0,0);
    driveL.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveR.brake();
}

void Chassis::tarePosition() {
        driveL.tare_position();
        driveR.tare_position();
}

void Chassis::turnHeading(float angle){
    turnHeading(angle, turnMaxVoltage, turnSettleError, turnSettleTime, turnTimeout, turnKp, turnKi, turnKd, turnStarti);
}

void Chassis::turnHeading(float angle, float turnMaxVoltage){
    turnHeading(angle, turnMaxVoltage, turnSettleError, turnSettleTime, turnTimeout, turnKp, turnKi, turnKd, turnStarti);
}

void Chassis::turnHeading(float angle, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout){
    turnHeading(angle, turnMaxVoltage, turnSettleError, turnSettleTime, turnTimeout, turnKp, turnKi, turnKd, turnStarti);
}

void Chassis::turnHeading(float angle, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout, 
        float turnKp, float turnKi, float turnKd, float turnStarti){
    desiredHeading = angle;
    // Desired heading carries over the angle from one movement to another. That way, if the robot doesn't
    // finish a turn movement, it will still drive at the angle that was specified in the turn movement.
    PID turnPID(reduceNegative180to180(angle - getAbsoluteHeading()), turnKp, turnKi, turnKd, turnStarti, turnSettleError, turnSettleTime, turnTimeout);
    while(turnPID.isSettled() == false){
        float error = reduceNegative180to180(angle - getAbsoluteHeading());
        // Reducing the angle to a value between -180 and 180 degrees ensures that the robot always takes the 
        // shorter path when making a turn.
        float output = turnPID.compute(error);
        output = clamp(output, -turnMaxVoltage, turnMaxVoltage);
        // printf("Error %f, output %f\n", error, output);
        driveVolt(output, -output);
        pros::Task::delay(10);
    }
    driveL.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveR.brake();
    driveVolt(0, 0);
}

void Chassis::leftPivot(float angle){
    leftPivot(angle, pivotMaxVoltage, pivotSettleError, pivotSettleTime, pivotTimeout, pivotKp, pivotKi, pivotKd, pivotStarti);
}

void Chassis::leftPivot(float angle, float pivotMaxVoltage){
    leftPivot(angle, pivotMaxVoltage, pivotSettleError, pivotSettleTime, pivotTimeout, pivotKp, pivotKi, pivotKd, pivotStarti);
}

void Chassis::leftPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout){
    leftPivot(angle, pivotMaxVoltage, pivotSettleError, pivotSettleTime, pivotTimeout, pivotKp, pivotKi, pivotKd, pivotStarti);
}

void Chassis::leftPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout, float pivotKp, float pivotKi, float pivotKd, float pivotStarti){
    desiredHeading = angle;
    PID pivotPID(reduceNegative180to180(angle - getAbsoluteHeading()), pivotKp, pivotKi, pivotKd, pivotStarti, pivotSettleError, pivotSettleTime, pivotTimeout);
    while (pivotPID.isSettled() == false) {
        float error = reduceNegative180to180(angle - getAbsoluteHeading());
        float output = pivotPID.compute(error);
        output = clamp(output, -pivotMaxVoltage, pivotMaxVoltage);
        driveVolt(output, 0);
        // printf("Error %f output %f\n", error, output);
        pros::Task::delay(10);
    }
    driveVolt(0, 0);
    driveL.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveR.brake();
}

void Chassis::rightPivot(float angle){
    rightPivot(angle, pivotMaxVoltage, pivotSettleError, pivotSettleTime, pivotTimeout, pivotKp, pivotKi, pivotKd, pivotStarti);
}

void Chassis::rightPivot(float angle, float pivotMaxVoltage){
    rightPivot(angle, pivotMaxVoltage, pivotSettleError, pivotSettleTime, pivotTimeout, pivotKp, pivotKi, pivotKd, pivotStarti);
}

void Chassis::rightPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout){
    rightPivot(angle, pivotMaxVoltage, pivotSettleError, pivotSettleTime, pivotTimeout, pivotKp, pivotKi, pivotKd, pivotStarti);
}

void Chassis::rightPivot(float angle, float pivotMaxVoltage, float pivotSettleError, float pivotSettleTime, float pivotTimeout, float pivotKp, float pivotKi, float pivotKd, float pivotStarti){
    desiredHeading = angle;
    PID pivotPID(reduceNegative180to180(angle - getAbsoluteHeading()), pivotKp, pivotKi, pivotKd, pivotStarti, pivotSettleError, pivotSettleTime, pivotTimeout);
    while (pivotPID.isSettled() == false) {
        float error = reduceNegative180to180(angle - getAbsoluteHeading());
        float output = pivotPID.compute(error);
        output = clamp(output, -turnMaxVoltage, turnMaxVoltage);
        driveVolt(0, -output);
        // printf("Error %f output %f\n", error, output);
        pros::Task::delay(10);
    }
    driveVolt(0, 0);
    driveL.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveR.brake();
}

float Chassis::getForwardTrackerPos(){
    if (type==NO_TRACKER_YES_ODOM){
        return(getRightPositionIn());
    } else if (type == TANK_ONE_ROTATION || type == TANK_TWO_ROTATION || type == HOLONOMIC_TWO_ROTATION) {
        return(0);//TODO implement return rotation forward tracker position
    } else {
        return(0);
    }
}

float Chassis::getSidewaysTrackerPos(){
    if (type==NO_TRACKER_YES_ODOM || type == TANK_ONE_ROTATION){
        return(0);
    } else if (type == TANK_TWO_ROTATION || type == HOLONOMIC_TWO_ROTATION) {
        return(0);//TODO implement return rotation forward tracker position
    } else {
        return(0);
    }
}

void Chassis::positionTrack(){
    while(1){
        odom.updatePos(getForwardTrackerPos(), getSidewaysTrackerPos(), getAbsoluteHeading());
        pros::delay(20);
    }
}

int Chassis::positionTrackTask(){
    chassis.positionTrack();
    return(0);
}

void Chassis::setHeading(float orientationDeg){
    inertial.set_heading(reduce0to360(orientationDeg*gyroScale/360.0));
}
void Chassis::setCoords(float xPos, float yPos, float orientationDeg){
    odom.setPos(xPos, yPos, orientationDeg, getForwardTrackerPos(), getSidewaysTrackerPos());
    setHeading(orientationDeg);
    odomTask = pros::Task(positionTrackTask);
}
float Chassis::getXPos(){
    return(odom.xPos);
}
float Chassis::getYPos(){
    return(odom.yPos);
}

void Chassis::driveToPoint(float xPos, float yPos){
    driveToPoint(xPos, yPos, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveToPoint(float xPos, float yPos, float driveMaxVoltage, float headingMaxVoltage){
    driveToPoint(xPos, yPos, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveToPoint(float xPos, float yPos, float driveMaxVoltage, float headingMaxVoltage, 
        float driveSettleError, float driveSettleTime, float driveTimeout){
    driveToPoint(xPos, yPos, driveMaxVoltage, headingMaxVoltage, driveSettleError, driveSettleTime, driveTimeout, 
        driveKp, driveKi, driveKd, driveStarti, headingKp, headingKi, headingKd, headingStarti);
}

void Chassis::driveToPoint(float xPos, float yPos, float driveMaxVoltage, float headingMaxVoltage, 
        float driveSettleError, float driveSettleTime, float driveTimeout, 
        float driveKp, float driveKi, float driveKd, float driveStarti, 
        float headingKp, float headingKi, float headingKd, float headingStarti){
    PID drivePID(hypot(xPos-getXPos(), yPos-getYPos()), driveKp, driveKi, driveKd, driveStarti, driveSettleError, driveSettleTime, driveTimeout);
    PID headingPID(reduceNegative180to180(toDeg(atan2(xPos-getXPos(), yPos-getYPos()))-getAbsoluteHeading()), headingKp, headingKi, headingKd, headingStarti);
    while(drivePID.isSettled() == false){
        float driveError = hypot(xPos-getXPos(), yPos-getYPos());
        // The drive error is just equal to the distance between the current and desired points.
        float headingError = reduceNegative180to180(toDeg(atan2(xPos-getXPos(), yPos-getYPos()))-getAbsoluteHeading());
        // This uses atan2(x,y) rather than atan2(y,x) because doing so places 0 degrees on the positive Y axis.
        float driveOutput = drivePID.compute(driveError);

        float headingScaleFactor = cos(toRad(headingError));
        driveOutput*=headingScaleFactor;
        // The scale factor slows the drive down the more it's facing away from the desired point,
        // and that way the heading correction has time to catch up.
        headingError = reduceNegative180to180(headingError);
        // Here we reduce -90 to 90 because this allows the robot to travel backwards if it's easier
        // to do so.
        float headingOutput = headingPID.compute(headingError);
        
        if (driveError < driveSettleError) { headingOutput = 0; }
        // This if statement prevents the heading correction from acting up after the robot gets close
        // to being settled.

        driveOutput = clamp(driveOutput, -fabs(headingScaleFactor)*driveMaxVoltage, fabs(headingScaleFactor)*driveMaxVoltage);
        headingOutput = clamp(headingOutput, -headingMaxVoltage, headingMaxVoltage);

        driveVolt(driveOutput+headingOutput, driveOutput-headingOutput);
        pros::Task::delay(10);
    }
    desiredHeading = getAbsoluteHeading();
    driveVolt(0, 0);
}

void Chassis::turnToPoint(float xPos, float yPos){
    turnToPoint(xPos, yPos, 0, turnMaxVoltage, turnSettleError, turnSettleTime, turnTimeout, turnKp, turnKi, turnKd, turnStarti);
}

void Chassis::turnToPoint(float xPos, float yPos, float extraAngleDeg){
    turnToPoint(xPos, yPos, extraAngleDeg, turnMaxVoltage, turnSettleError, turnSettleTime, turnTimeout, turnKp, turnKi, turnKd, turnStarti);
}

void Chassis::turnToPoint(float xPos, float yPos, float extraAngleDeg, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout){
    turnToPoint(xPos, yPos, extraAngleDeg, turnMaxVoltage, turnSettleError, turnSettleTime, turnTimeout, turnKp, turnKi, turnKd, turnStarti);
}

void Chassis::turnToPoint(float xPos, float yPos, float extraAngleDeg, float turnMaxVoltage, float turnSettleError, float turnSettleTime, float turnTimeout, float turnKp, float turnKi, float turnKd, float turnStarti)
{
    float angle = toDeg(atan2(xPos - getXPos(),yPos - getYPos()));
    PID turnPID(reduceNegative180to180(angle - getAbsoluteHeading()), turnKp, turnKi, turnKd, turnStarti, turnSettleError, turnSettleTime, turnTimeout);
    while(turnPID.isSettled() == false){
        printf("Heading %f\n", getAbsoluteHeading());
        printf("Inertial Heading %f\n", inertial.get_heading());
        angle = toDeg(atan2(xPos - getXPos(),yPos - getYPos()));
        printf("Angle %f\n", angle);
        float error = reduceNegative180to180(angle - getAbsoluteHeading() + extraAngleDeg);
        // Using atan2(x,y) puts 0 degrees on the positive Y axis.
        float output = turnPID.compute(error);
        output = clamp(output, -turnMaxVoltage, turnMaxVoltage);
        printf("Error %f, output %f\n", error, output);
        driveVolt(output, -output);
        pros::Task::delay(10);
    printf("Again\n");
    }
    printf("Done turning\n");
    driveVolt(0,0);
    desiredHeading = getAbsoluteHeading();
    driveL.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_mode_all(MOTOR_BRAKE_HOLD);
    driveR.brake();
}