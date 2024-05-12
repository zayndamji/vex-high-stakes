#ifndef _GT_ODOM_H
#define _GT_ODOM_H

class Odom
{
private:
  float forwardTrackerCenterDist;
  float sidewaysTrackerCenterDist;
  float forwardTrackerPos;
  float sideWaysTrackerPos;
public:
  float xPos;
  float yPos;
  float orientationDeg;
  void setPos(float xPos, float yPos, float orientationDeg, float forwardTrackerPos, float sideWaysTrackerPos);
  void updatePos(float forwardTrackerPos, float sideWaysTrackerPos, float orientationDeg);
  void setPhysicalDist(float forwardTrackerCenterDist, float sidewaysTrackerCenterDist);
};

#endif //_GT_ODOM_H