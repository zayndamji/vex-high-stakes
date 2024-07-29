const autonCode = ``;

const delays = autonCode.split('\n').filter(e => e.trim().startsWith('pros::delay')).map(e => parseInt(e.substring(e.indexOf('(')+1, e.indexOf(')'))));
console.log(delays.reduce((partialSum, a) => partialSum + a, 0));