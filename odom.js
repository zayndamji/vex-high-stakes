const horizontalOffset = -5.5;
const verticalOffset = -3.09375;

const odomPose = {
  x: 0,
  y: 0,
  theta: 0
};

let prevVertical = 0;
let prevHorizontal = 0;

function processData(vertical, horizontal, heading) {
  let deltaX = vertical - prevVertical;
  let deltaY = horizontal - prevHorizontal;

  // update the previous sensor values
  prevVertical = vertical;
  prevHorizontal = horizontal;

  // calculate the heading of the robot
  let deltaHeading = heading - odomPose.theta;
  let avgHeading = odomPose.theta + deltaHeading / 2;

  // calculate local x and y
  let localX = 0;
  let localY = 0;
  if (deltaHeading == 0) { // prevent divide by 0
    localX = deltaX;
    localY = deltaY;
  } else {
    localX = 2 * sin(deltaHeading / 2) * (deltaX / deltaHeading + horizontalOffset);
    localY = 2 * sin(deltaHeading / 2) * (deltaY / deltaHeading + verticalOffset);
  }

  // calculate global x and y
  odomPose.x += localY * sin(avgHeading);
  odomPose.y += localY * cos(avgHeading);
  odomPose.x += localX * -cos(avgHeading);
  odomPose.y += localX * sin(avgHeading);
  odomPose.theta = heading;
}

const fs = require('fs');
const data = fs.readFileSync('data.csv').split('\n').map(e => e.split(','));
for (const [vertical, horizontal, heading] of data) {
  processData(vertical, horizontal, heading);
  console.log(odomPose);
}