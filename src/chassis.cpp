#include "main.h"
#include "pros/rtos.hpp"
Chassis::Chassis(enum::chassisTypes type, std::vector<pros::Motor> driveLArr, std::vector<pros::Motor> driveRArr, 
            float wheelDiameter, float wheelRatio, float gyroScale, float forwardTrackerCenterDist, float forwardTrackerDiameter, 
            float sidewaysTrackerCenterDist, float sidewaysTrackerDiameter) :
    type(type),
    driveL(driveLArr),
    driveR(driveRArr),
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

void Chassis::imuLoadingDisplay(int iter){
    // If the lcd is already initialized, don't run this function
    if (pros::lcd::is_initialized()) return;

    // Boarder
    int boarder = 50;

    // Create the boarder
    pros::screen::set_pen(COLOR_WHITE);
    for (int i = 1; i < 3; i++) {
        pros::screen::draw_rect(boarder + i, boarder + i, 480 - boarder - i, 240 - boarder - i);
    }

    // While IMU is loading
    if (iter < 2000) {
        static int last_x1 = boarder;
        pros::screen::set_pen(0x00FF6EC7);  // EZ Pink
        int x1 = (iter * ((480 - (boarder * 2)) / 2000.0)) + boarder;
        pros::screen::fill_rect(last_x1, boarder, x1, 240 - boarder);
        last_x1 = x1;
    }
    // Failsafe time
    else {
        static int last_x1 = boarder;
        pros::screen::set_pen(COLOR_RED);
        int x1 = ((iter - 2000) * ((480 - (boarder * 2)) / 1000.0)) + boarder;
        pros::screen::fill_rect(last_x1, boarder, x1, 240 - boarder);
        last_x1 = x1;
    }
}

bool Chassis::imuCalibrate(bool runLoadingAnimation) {
    inertial.reset();
    int iter = 0;
    while (true) {
        iter += 20;

        if (runLoadingAnimation) imuLoadingDisplay(iter);

        if (iter >= 2000) {
            if (!(inertial.get_status() & pros::c::E_IMU_STATUS_CALIBRATING)) {
                break;
            }
            if (iter >= 3000) {
                printf("No IMU plugged in, (took %d ms to realize that)\n", iter);
                return false;
            }
        }
        pros::delay(20);
    }
    controller.rumble(".");
    printf("IMU is done calibrating (took %d ms)\n", iter);
    return true;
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
    return(driveL.get_positions()[0]*driveInchesToDegRatio);
}

float Chassis::getRightPositionIn(){
    return(driveR.get_positions()[0]*driveInchesToDegRatio);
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

void Chassis::driveWithDistanceSensor(float volts, int distance) {
    driveVolt(volts, volts);
    while (poleDistanceSensor.get() > distance) {
        pros::delay(2);
    }
    driveVolt(0,0);
    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveR.brake();
}

float Chassis::getLeftDriveVelocity(){
    std::vector<double> leftVels = driveL.get_actual_velocities();
    float leftDriveVel = 0.0;

    for (auto i : leftVels){
        leftDriveVel += i;
    }

    return leftDriveVel/sizeof(leftVels);
}

float Chassis::getRightDriveVelocity(){
    std::vector<double> rightVels = driveR.get_actual_velocities();
    float rightDriveVel = 0.0;

    for (auto i : rightVels){
        rightDriveVel += i;
    }

    return rightDriveVel/sizeof(rightVels);
}

void Chassis::setBrakeMode(pros::motor_brake_mode_e_t motorBrakeMode){
    driveL.set_brake_modes(motorBrakeMode);
    driveR.set_brake_modes(motorBrakeMode);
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
    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveR.brake();
}

void Chassis::simpleDriveForward(int dist, float speed) {
        driveL.tare_position();
        driveR.tare_position();
        float startAvgPosition = (getLeftPositionIn()+getRightPositionIn())/2.0;
        float currPos = 0;
        do {
            driveVolt(speed, speed);
			pros::delay(2);
            currPos = ((getLeftPositionIn()+getRightPositionIn())/2.0) - startAvgPosition;
        } while (currPos < dist);

        driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveL.brake();
        driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveR.brake();
        drive(0, 0);
}

void Chassis::simpleDriveForward(int dist, float speed, double timeout) {
    driveL.tare_position();
    driveR.tare_position();
    float startAvgPosition = (getLeftPositionIn()+getRightPositionIn())/2.0;
    float startTime = pros::millis();
    float currPos = 0;
    do {
        driveVolt(speed, speed);
        pros::delay(2);
        currPos = ((getLeftPositionIn()+getRightPositionIn())/2.0) - startAvgPosition;
    } while (currPos < dist && (pros::millis() - startTime) < timeout);

    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveR.brake();
    drive(0, 0);
}

void Chassis::simpleDriveBackward(int dist, float speed) {
        driveL.tare_position();
        driveR.tare_position();

        float startAvgPosition = (getLeftPositionIn()+getRightPositionIn())/2.0;
        float currPos = 0;

        do {
            driveVolt(-speed, -speed);
			pros::delay(2);
            currPos = ((getLeftPositionIn()+getRightPositionIn())/2.0) - startAvgPosition;
        } while (fabs(currPos) < dist);

        driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveL.brake();
        driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveR.brake();
        drive(0, 0);
}

void Chassis::simpleDriveBackward(int dist, float speed, double timeout) {
        driveL.tare_position();
        driveR.tare_position();

        float startAvgPosition = (getLeftPositionIn()+getRightPositionIn())/2.0;
        double startTime = pros::millis(); // ENDED HERE
        float currPos = 0;

        do {
            driveVolt(-speed, -speed);
			pros::delay(2);
            currPos = ((getLeftPositionIn()+getRightPositionIn())/2.0) - startAvgPosition;
        } while (fabs(currPos) < dist && (pros::millis() - startTime) < timeout);

        driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveL.brake();
        driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveR.brake();
        drive(0, 0);
}

void Chassis::scoreTriball(float dist, float speed, float stopTime) {
        driveL.tare_position();
        driveR.tare_position();
        float startTime = pros::millis();
        float delta_vel_max = 0.5*speed; // in volts
        float startAvgPosition = (getLeftPositionIn()+getRightPositionIn())/2.0;
        float currPos = 0;
        float actual_vel = (rightMotorB.get_actual_velocity() + leftMotorB.get_actual_velocity()) / 2.0;

        do {
            driveVolt(-speed, -speed);
            actual_vel = (leftMotorB.get_actual_velocity() + rightMotorB.get_actual_velocity()) / 2.0;
			pros::delay(10);
            currPos = ((getLeftPositionIn()+getRightPositionIn())/2.0) - startAvgPosition;
            printf("Velocity: %f\n", actual_vel);
            printf("Time Diff: %f", pros::millis()-startTime);
        } while (fabs(currPos) < dist && (fabs(-speed/12 * 600 - actual_vel) < delta_vel_max/12*600 || (pros::millis()-startTime) < stopTime));
    
        printf("End Dist: %f", fabs(currPos-startAvgPosition));
        driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveL.brake();
        driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
        driveR.brake();
        drive(0, 0);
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
    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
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
    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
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
    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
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
    driveL.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveL.brake();
    driveR.set_brake_modes(MOTOR_BRAKE_HOLD);
    driveR.brake();
}

void Chassis::pitchTrack(){
    while(1){
        float pitch = getAbsolutePitch();
        printf("Pitch: %f\n", pitch);
        if (fabs(pitch) > 7){
            controller.rumble(".");
        }
        pros::delay(500);
    }
}

int Chassis::pitchTrackTask(){
    inertial.set_roll(0);
    int climbToggleCount = 0;
    float pitch = chassis.getAbsolutePitch();
    printf("Pitch: %f\n", pitch);
    while (climbToggleCount < 2){
        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y)){
            climbToggleCount += 1;
            while(controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y)){
                pros::delay(20);
            }
        }
        float pitch = chassis.getAbsolutePitch();
        printf("Pitch: %f\n", pitch);
        pros::delay(500);
    }
    chassis.pitchTrack();
    return(0);
}

/* time track task: keeps count of the current time*/
int Chassis::timeTrack() {
    double delay = 20;
    while (1) {
        chassis.timeElapsed += delay;
        pros::delay(delay);
    }

    return(0);
}