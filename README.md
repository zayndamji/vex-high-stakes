# vex-high-stakes

Code for 11101B's robot in the 2024-25 VEX V5 Robotics Competition season, built with PROS.

This contains the code we ran at VEX Worlds 2025, including our own library, `barc`, a color sorting mechanism, an arm controller, the match and skills autons, and a selector on the brain screen for alliance color and auton type.

`barc` tracks position with odometry from two tracking wheels and an IMU, and can also correct it with distance sensors. Its movements are `moveToPoint`, `turnToPoint`, `turnToHeading` and `moveDistance`. Each one runs on PID with exit conditions. The movement code is built on top of [LemLib](https://github.com/LemLib/LemLib).

The `Intake` class sorts rings by color with an optical sensor, and the `Arm` class moves the arm between set states for loading and scoring.

## Layout

| Path | What it holds |
|---|---|
| `src/main.cpp` | Initialize, autonomous and driver control |
| `src/config.cpp` | Ports, chassis, odometry and PID constants |
| `src/selector.cpp` | Auton selector on the brain screen |
| `src/autons/` | Match autons in `negative.cpp` and `positive.cpp`, and skills in `skills.cpp` |
| `src/barc/`, `include/barc/` | The `barc` library, including movement algorithms, arm control, optical sensor-based color sort, and utilities |
| `record/` | Script that records an auton run and posts it to Slack |
| `firmware/`, `include/pros/`, `include/liblvgl/` | PROS kernel 4.1.1 and LVGL 8.3.8 |

## Build

Needs the PROS CLI or the PROS extension for VS Code.

```bash
pros make
pros upload
```

## Recording runs

`record/record.js` opens a PROS terminal and starts a Camo Studio recording when the auton starts. It stops the recording when the brain prints the auton's duration, then posts the video and the terminal log to Slack. It only runs on macOS.

```bash
npm install --prefix record
cp .env.example .env    # then fill in the values
node record/record.js
```

| Variable | What it is |
|---|---|
| `SLACK_TOKEN` | Slack bot token with the `files:write` scope |
| `SLACK_CHANNEL_ID` | Channel the run is posted to |
| `RECORDINGS_DIR` | Folder Camo Studio saves recordings to |
