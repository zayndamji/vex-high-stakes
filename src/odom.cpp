#include "main.h"

void Odom::setPhysicalDist(float forwardTrackerCenterDist, float sidewaysTrackerCenterDist){
    this->forwardTrackerCenterDist = forwardTrackerCenterDist;
    this->sidewaysTrackerCenterDist = sidewaysTrackerCenterDist;
}

void Odom::setPos(float xPos, float yPos, float orientationDeg, float forwardTrackerPos, float sideWaysTrackerPos){
    this->forwardTrackerPos = forwardTrackerPos;
    this->sideWaysTrackerPos = sideWaysTrackerPos;
    this->xPos = xPos;
    this->yPos = yPos;
    this->orientationDeg = orientationDeg;
}

void Odom::updatePos(float forwardTrackerPos, float sideWaysTrackerPos, float orientationDeg){
    float forwardDelta = forwardTrackerPos-this->forwardTrackerPos;
    float sidewaysDelta = sideWaysTrackerPos-this->sideWaysTrackerPos;
    this->forwardTrackerPos = forwardTrackerPos;
    this->sideWaysTrackerPos = sideWaysTrackerPos;
    float orientationRad = toRad(orientationDeg);
    float prevOrientationRad = toRad(this->orientationDeg);
    float orientationDeltaRad = orientationRad-prevOrientationRad;
    this->orientationDeg = orientationDeg;

    float localXPos;
    float localYPos;

    if (orientationDeg == 0){
        localXPos = sidewaysDelta;
        localYPos = forwardDelta;
    } else if (orientationDeltaRad != 0) {
        localXPos = (2*sin(orientationDeltaRad))*((sidewaysDelta/orientationDeltaRad)+sidewaysTrackerCenterDist);
        localYPos = (2*sin(orientationDeltaRad))*((forwardDelta/orientationDeltaRad)+forwardTrackerCenterDist);
    } else {
        localXPos = 0;
        localYPos = 0;
    }

    float localPolarAngle;
    float localPolarLength;

    if (localXPos == 0 && localYPos == 0){
        localPolarAngle = 0.0;
        localPolarLength = 0.0;
    } else {
        localPolarAngle = atan2(localYPos, localXPos);
        localPolarLength = sqrt(pow(localXPos, 2) + pow(localYPos, 2));
    }

    float globalPolarAngle = localPolarAngle - prevOrientationRad - (orientationDeltaRad/2);

    float xPosDelta = localPolarLength*cos(globalPolarAngle);
    float yPosDelta = localPolarLength*sin(globalPolarAngle);

    xPos += xPosDelta;
    yPos += yPosDelta;
}