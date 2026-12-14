# Hardware acceptance record

**Status: not tested on hardware.** Use a separate copy of this record for each assembly. Record actual observations; a serial step count is not a displacement measurement.

## Test configuration

Record the firmware revision, motor steps per revolution, screw lead, MS1-MS3 settings, driver current limit, frame spacing, settle time and measuring instrument. These checks assume the [default configuration](../firmware/FocusStackRail/RailConfig.h) and a horizontal stage.

| Check | Procedure and expected behavior | Result |
| --- | --- | --- |
| Startup and direction | With the stage unloaded near mid-travel, power up and press NEXT. Frame 1 must have zero step pulses. Confirm that the first advance moves in the intended direction. | Not tested |
| Limit and STOP inputs | Test both end limits and STOP individually. For each, confirm that the driver disables, the LED blinks and releasing the switch does not restart motion. Inspect and reposition before reset. | Not tested |
| Full stack | Capture 21 frames. Expect 20 advances, 80 pulses per advance and 1,600 commanded pulses in total. Confirm that holding NEXT does not skip a frame and the final acknowledgement does not move the stage. | Not tested |
| Travel and repeatability | Take up backlash from the same direction, zero a dial indicator and measure the full stack travel. Repeat three times. Record each displacement, its deviation from the 2.00 mm command and the spread between runs. | Not measured |
| Optical overlap | Photograph a stationary subject at the intended magnification. Check adjacent frames for overlapping sharp regions and inspect for motion blur. Record the lens settings, frame spacing and settle time used. | Not tested |

If the measured displacement is consistently scaled, check screw **lead per revolution** and the physical microstep settings against the firmware. If motion is intermittent, inspect the mechanics and driver current setting before slowing the motor by increasing `pulsePeriodUs`. If adjacent sharp regions do not overlap, reduce `spacingUm` and repeat the capture.
