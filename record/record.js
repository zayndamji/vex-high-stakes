const { goto, dragto, click, type, waitUntilMouseMovement, Key, rightClick, getClipboard, screenshot, multiClick, doubleClick } = require('./nutjs');
const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));
const { spawn } = require('child_process');

const recordingsDir = process.env.RECORDINGS_DIR;

async function goToApplication(name) {
  await type(Key.Space, [Key.LeftSuper]);
  await type(name);
  await type(Key.Enter);
  await sleep(100);
}

async function run() {
  if (process.argv[2] != '--no-music') {
    await goToApplication("Microsoft Ed");
    await type(Key.Space);
  }

  let step = 0;

  const proc = spawn('pros', ['terminal'], { stdio: ['inherit', 'pipe', 'pipe'] });

  proc.stdout.on('data', (chunk) => {
    chunk = chunk.toString().trim();
    console.log(chunk);

    if (chunk == 'Established terminal connection') {
      step = 1;
    }

    if (chunk.startsWith('Autonomous ended at:')) {
      step = 4;
      proc.kill();
    }
  });

  while (step < 1) {
    await sleep(20);
  }

  if (process.argv[2] != '--no-music') {
    await goToApplication("Visual Studio Co");
  }
  await type(Key.R, [Key.LeftShift, Key.LeftSuper]);
  step = 2;

  await goToApplication("Camo Stud");
  await sleep(4000);
  await type(Key.R, [Key.LeftSuper]);
  step = 3;

  while (step < 4) {
    await sleep(20);
  }

  await goToApplication("Visual Studio Co");
  await type(Key.D, [Key.LeftShift, Key.LeftSuper]);
  step = 5;

  await goToApplication("Camo Stud");
  await sleep(1500);
  await type(Key.R, [Key.LeftSuper]);
  step = 6;

  if (process.argv[2] != '--no-music') {
    await goToApplication("Microsoft Ed");
    await type(Key.Space);
  }

  await goToApplication("Find");
  await sleep(500);
  await type(Key.G, [Key.LeftShift, Key.LeftSuper]);
  await type(recordingsDir);
  await type(Key.Return);
  await sleep(500);
  step = 7;

  await goto(500, 210);
  await doubleClick();
  await sleep(1000);
  await type(Key.Space);
  step = 8;
} run();