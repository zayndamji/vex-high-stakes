const { goto, dragto, click, type, waitUntilMouseMovement, Key, rightClick, getClipboard, screenshot, multiClick, doubleClick } = require('./nutjs');
const recordingsDir = process.env.RECORDINGS_DIR;
const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));

async function main() {
  await goto(270, 855);
  await click();
  await type(Key.Space);

  await goto(1000, 855);
  await click();
  await type(Key.R, [Key.LeftSuper]);
  await sleep(17500);
  await type(Key.R, [Key.LeftSuper]);

  await goto(205, 855);
  await click();
  await sleep(500);
  await type(Key.D, [Key.LeftShift, Key.LeftSuper]);

  await goto(270, 855);
  await click();
  await type(Key.Space);

  await goto(85, 855);
  await click();
  await sleep(500);
  await type(Key.G, [Key.LeftShift, Key.LeftSuper]);
  await type(recordingsDir);
  await type(Key.Return);
  await sleep(500);

  await goto(500, 210);
  await doubleClick();
  await sleep(500);
  await type(Key.Space);
} main();