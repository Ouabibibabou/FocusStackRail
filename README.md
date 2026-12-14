# FocusStackRail

FocusStackRail controls a horizontal specimen stage for macro focus stacking. An Arduino Uno R3 and an A4988 stepper driver advance the specimen through the focal plane while the camera and lens remain fixed. The operator triggers each exposure; the firmware controls stage movement and the delay before the next shot. It does not trigger the shutter or merge images.

## Capture sequence

Press **NEXT** to start at the current position. When the ready LED lights, take the first exposure without moving the stage. After each exposure finishes, press **NEXT** to advance by one interval. The LED turns off during movement and lights again after the settling delay. Acknowledging the final exposure disables the driver without moving or returning the stage to its start position.

| Default setting | Value |
| --- | --- |
| Frames per stack | 21 (20 moves) |
| Frame spacing | 0.10 mm |
| Total commanded travel | 2.00 mm |
| Settling delay | 800 ms |

The controller counts step pulses; it has no position or vibration sensor. The ready LED indicates that the configured delay has elapsed, not that the stage position or image sharpness has been measured.

## Hardware setup and upload

1. Follow the [wiring and commissioning guide](docs/setup.md). Wire both normally closed end stops and the STOP button before powering the motor.
2. Set the motor steps per revolution, driver microstepping and screw lead in [RailConfig.h](firmware/FocusStackRail/RailConfig.h). The defaults assume 200 full steps per revolution, 1/8 microstepping and 2 mm of travel per revolution.
3. Open [FocusStackRail.ino](firmware/FocusStackRail/FocusStackRail.ino) in the Arduino IDE, select **Arduino Uno** and upload. No third-party Arduino libraries are required. For a frame log, open the serial monitor at 115200 baud before starting the stack.
4. Make the first run without a specimen near the middle of the rail. Verify travel direction, clearance and each stop before operating near the lens.

## Build and test

Run the following from the repository root. The [CI workflow](.github/workflows/verify.yml) uses Arduino CLI 1.3.1, Arduino AVR Boards 1.8.6 and Node.js 22. Node.js and npm are needed only for simulator tests.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.6
arduino-cli compile --fqbn arduino:avr:uno --output-dir build firmware/FocusStackRail
npm ci
npm test
```

The [regression suite](tests/rail.test.cjs) runs the compiled firmware in an AVR simulator. It checks the pulse count for a full stack, button handling, and interlock behavior at startup and during motion. The Uno build and four simulator tests have passed locally. Physical travel, repeatability and photographic performance remain unverified; the [hardware acceptance record](docs/acceptance.md) describes how to measure them.
