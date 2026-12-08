# Dev log

## 2026-10-16
- Parts arrived.
- Set up pico-sdk via the Raspberry Pi Pico VS Code extension; board set to `adafruit_feather_rp2040`.
- Blink working on GPIO 13.
- Planned the wiring and found missing pieces:
    - Motor supply: the motor needs its own 12 V supply (USB's 5 V is too close to the TMC2209's 4.75 V minimum), so ordered an Adafruit USB-C PD Switchable breakout (#5991) to get 12 V from a power bank.
    - Switched to the Adafruit TMC2209 breakout (#6121) for its screw terminals for the motor and power, its onboard capacitor, and to keep the parts consistent.
    - The driver's header pins need soldering, so ordered a soldering iron.
- Next: connect the motor and get it running.

## 2026-11-16
- Remaining parts arrived.
- PD board set to 12 V with the DIP switch; measured 11.97 V at the output.
- Soldered the TMC2209 headers.
- Wired the bench test:
    - Feather → driver: GPIO 24 = STEP, GPIO 25 = DIR, GPIO 18 (SCK) = EN, with 3.3 V and GND from the breadboard rails.
    - Motor → driver: green 1B, black 1A, red 2A, blue 2B.
    - PD board → driver ⊕/⊖. 12 V stays off the breadboard.
    - Current knob set to about 1/3 (~0.7 A).
- Motor spinning from firmware at 1000 steps/s.
    - Bug: used `sleep_ms` instead of `sleep_us`, so it stepped 1000× too slow.
- Verified 1/16 microstepping: the output shaft turned a quarter turn in about 75 s, which matches 200 × 16 × 99.548 = 318,554 steps per revolution.
- Motor stayed cool to the touch after a long run at ~0.7 A.
- Sidereal-rate firmware working:
    - Step interval = 86,164.09 s ÷ 318,554 steps = 270,484.46 µs (~3.7 steps/s).
    - Each step is scheduled against the start time (step n at n × 270,484.46 µs) instead of sleeping a fixed gap, so rounding and loop delays don't add up over time.
    - STEP pulse shortened to 10 µs; LED toggles each step as a rate check (counted ~37–40 blinks in 20 s, expected 37).
- Next: mechanical build.

<img src="images/2026-11-16-bench-wiring.jpg" width="400">

- Moved from the breadboard to the FeatherWing Tripler:
    - The TMC2209's single row of 10 pins lines up with one Feather header strip, so the driver plugs straight into an empty slot. Every slot mirrors the Feather's pins, so no wiring is needed.
    - Placed so VDD lands on 3.3V and GND on GND; the rest of the pins fall on GPIOs.
    - Remapped pins: DIR = A0 (GPIO 26), STEP = A1 (27), MS1 = A2 (28), MS2 = A3 (29), EN = MO (19).
    - MS1/MS2 are now driven high from firmware instead of tied to 3.3V, so microstepping can be changed in software.
    - DIAG, INDEX and UART land on GPIO 24, 25 and 18; left as inputs.
    - Tested the new pin map on the breadboard first, then moved to the Tripler. Checked continuity across slots and measured 3.3 V at the driver's VDD before running.
    - Bug: called `gpio_put` on MS1/MS2 before `gpio_init`/`gpio_set_dir`, so they never went high. Fixed the order to init → put → set_dir.

    <img src="images/2026-11-16-tripler.jpg" width="400">

## 2026-11-21
- Chose a wood frame over a 3D-printed one for now, since it's stiffer, cheaper and quicker to build.
- Picked poplar over plywood: it's smooth, holds screws well and comes in widths that fit the base and spine.
- Bought the build materials: poplar boards, screws, tacks and drill bits.
- Planned the rough build: how the parts get anchored to the frame.
- Next: blueprint, with measurements, cuts, part placement and USB access.
    
## 2026-12-05
- Short brainstorm on the frame layout.
- Measured the parts that set the frame size:
    - Motor: 1 5/8" wide (planning around 1 3/4" for clearance).
    - Electronics (Tripler + Feather + driver): about 2 3/4" × 2" × 1".
- Stopped there: the shelf heights depend on the full rod stack, so it has to be assembled first.
- Next: dry-fit the rod assembly and measure its height.

<img src="images/2026-12-05-brainstorm.jpg" width="400">

## 2026-12-08
- Dry-fit the drive stack: motor → flex coupler → 8 mm rod through both KFL08 bearings → rigid coupler → M8 stud → ball head.
- Decided on the frame design:
    - Walls with shelves held between them.
    - Open front, with the rear wall fitted between the two side walls so every piece fits the 3.5"-wide board.
    - Two bearing shelves spread apart (wider spacing means less wobble), with the motor bolted under the lower shelf.
    - Separate side bay for the electronics, with a USB port opening and a hole for the motor wires.
    - - 7.5" tall walls; about 7" of interior height below the top shelf for the drive stack.
- Planned the cut list from the 1/2" × 3 1/2" × 4' poplar board: base, two side walls, divider, rear wall, two shelves and an electronics bay cover.
- Prepped the board for cutting.
- Next: cut the pieces and begin assembling and drilling holes.

<img src="images/2026-12-08-drive-stack.jpg" width="400">
<img src="images/2026-12-08-frame-sketch.jpg" width="400">
<img src="images/2026-12-08-wood-prepped.jpg" width="400">