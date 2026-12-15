# Design math

The numbers behind the firmware constants and design choices.

## Tracking rate
The sky turns once per **sidereal day**: 86,164.09 s (23 h 56 min 4 s), not 24 h.

- 360° ÷ 86,164.09 s = **0.004178°/s** = **15.04″/s**

## Steps per output revolution
| Stage | Value |
|---|---|
| Motor full steps per rev | 200 (1.8°/step) |
| Microstepping | 16 |
| Gearbox ratio (datasheet) | 99.548 : 1 |
| **Microsteps per output rev** | 200 × 16 × 99.548 = **318,553.6** |

## Step interval
- 86,164.09 s ÷ 318,553.6 steps = **270,485.38 µs per step**
- = **3.697 steps/s**

This is `STEP_INTERVAL_US` in the firmware.

## Step size
- 360° ÷ 318,553.6 = **0.00113° per microstep** = **4.07″**

## Why 1/16 microstepping
The TMC2209's MS1/MS2 pins can select 1/8, 1/16, 1/32 or 1/64. I chose 1/16:

- **The camera sets the limit.** Canon 7D (4.3 µm pixels) at 85 mm:
  206.265 × 4.3 µm ÷ 85 mm ≈ **10.4″ per pixel**. One 1/16 step (4.07″) is already under half a pixel.
- **Finer steps aren't more accurate.** Microsteps are electrical in-between positions. Gearbox error and motor imperfections are larger than 4″, so 1/32 or 1/64 adds resolution on paper, not real accuracy. Torque per microstep also drops.
- **The driver smooths it anyway.** The TMC2209 interpolates to 1/256 internally, so motion is smooth and quiet at 1/16.

## Step timing
Each step is scheduled against the start time instead of sleeping a fixed gap:

- step *n* fires at *n* × 270,485.38 µs after start

Rounding (the fraction of a µs that `sleep_us` can't represent) and loop overhead can't build up this way, because every step aims at its own exact time. The error on any one step stays under ~1 µs and never grows.

## Gear ratio sensitivity
The seller listing said 99.05; the datasheet says 99.548, a **0.5%** difference.

- A 0.5% rate error = 0.005 × 15.04″/s ≈ **4.5″ of drift per minute**
- At ~10.4″/pixel, that's roughly half a pixel per minute

Small but real, so the ratio should be measured (see verification).

## Verification
| Test | Expected | Measured |
|---|---|---|
| PD board output | 12 V | 11.97 V |
| Quarter turn at 1000 steps/s | 318,553.6 ÷ 4 ÷ 1000 ≈ 80 s | ~75 s (by eye) |
| LED blinks at sidereal rate (2 steps per blink) | 37 in 20 s | ~37–40 (by eye) |
| Actual gear ratio | 99.548 | TBD |