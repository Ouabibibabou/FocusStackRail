# Wiring and first run

[Project overview](../README.md)

Use a classic Uno R3, a four-wire bipolar stepper and a Pololu-style A4988 carrier. Defaults assume a 200-full-step/rev motor, 1/8 microstepping and a 2 mm/rev lead screw. Use a horizontal stage: the motor is disabled on a fault or after the final confirmation.

| Connection | Wiring |
| --- | --- |
| D2 / D3 / D4 | STEP / DIR / active-low ENABLE. Pull ENABLE up to 5 V with 10 kilohm so it is disabled during reset. Use 10 kilohm pulldowns on STEP and DIR. |
| D5 | Normally open NEXT button to GND. |
| D6 | Both normally closed end limits and the normally closed STOP button in series to GND. An open wire or switch latches a software stop. This is **not** a hardware power disconnect. |
| Built-in LED | Steady: take a photo. Fast blink: inspect the stop circuit and reset. |
| A4988 logic | VDD, RESET and SLEEP to 5 V; logic ground to Uno GND. For 1/8 step, MS1 and MS2 high, MS3 low. |
| A4988 motor supply | External 12 V to VMOT, common ground; fit a 100 uF electrolytic rated at least 25 V close to VMOT, observing polarity. Do not connect 12 V to the Uno 5 V pin. |
| Motor coils | One coil to 1A/1B, the other to 2A/2B. |

Wire with power disconnected. Set the driver current limit for **your** carrier and motor using the [carrier manufacturer's instructions](https://www.pololu.com/product/1182). Do not plug or unplug the motor while powered.

## Commissioning

- Test without a specimen near the middle of the rail. Check that power-up causes no motion. Start with NEXT. The first ready indication must occur at position zero. Confirm direction and clearance before approaching the lens.
- Trip each end limit and STOP individually. The driver must turn off and remain off after the contact closes. Inspect and reposition before resetting. Install the limits so they act before a mechanical collision.
- For a stack, wait for the ready LED, take a photo manually, then press NEXT **after exposure ends**. The final confirmation disables the motor without an extra move. Reset before the next stack.
- The default final frame is reported as `SHOOT 21/21  commanded_steps=1600`. Steps are commanded, not measured. Check actual travel with a dial indicator on three same-direction runs. Adjust step spacing to the overlap observed in real images, not just the nominal screw resolution.
