const { goto, dragto, click, type, waitUntilMouseMovement, Key, rightClick, getClipboard, screenshot, multiClick, doubleClick } = require('./nutjs');
const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));
const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');

const recordingsDir = process.env.RECORDINGS_DIR;

async function goToApplication(name) {
  await type(Key.Space, [Key.LeftSuper]);
  await type(name);
  await type(Key.Enter);
  await sleep(100);
}

async function run() {
  let log = new Date(Date.now()).toLocaleString() + '\n';
  console.log(log);

  await type(Key.AudioPause);

  let step = 0;

  const proc = spawn('pros', ['terminal'], { stdio: ['inherit', 'pipe', 'pipe'] });

  proc.stdout.on('data', (chunk) => {
    chunk = chunk.toString().trim();
    console.log(chunk);
    log += chunk + '\n';

    if (chunk == 'Established terminal connection') {
      step = 1;
    }

    if (chunk.startsWith('Program start.')) {
      step = 2;
    }

    if (chunk.startsWith('Autonomous Duration:')) {
      step = 3;
      proc.kill();
    }
  });

  while (step < 1) {
    await sleep(20);
  }

  await type(Key.R, [Key.LeftShift, Key.LeftSuper]);

  await goToApplication("Camo Stud");

  await sleep(2000);
  await type(Key.R, [Key.LeftSuper]);

  while (step < 3) {
    await sleep(20);
  }

  await goToApplication("Visual Studio Co");
  await type(Key.D, [Key.LeftShift, Key.LeftSuper]);

  await goToApplication("Camo Stud");
  await sleep(1500);
  await type(Key.R, [Key.LeftSuper]);

  await type(Key.AudioPause);

  const recentFile = fs.readdirSync(recordingsDir).at(-1);
  spawn('open', [path.join(recordingsDir, recentFile)], { stdio: ['inherit', 'inherit', 'inherit'] });
  await sleep(1000);
  await type(Key.Space);

  fs.writeFileSync(path.join(recordingsDir, recentFile.replace('.mov', '.txt')), log);
} run();