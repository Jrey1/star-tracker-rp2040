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
    - 7.5" tall walls; about 7" of interior height below the top shelf for the drive stack.
- Planned the cut list from the 1/2" × 3 1/2" × 4' poplar board: base, two side walls, divider, rear wall, two shelves and an electronics bay cover.
- Prepped the board for cutting.
- Next: cut the pieces and begin assembling and drilling holes.

<img src="images/2026-12-08-drive-stack.jpg" width="650">
<img src="images/2026-12-08-frame-sketch.jpg" width="400">
<img src="images/2026-12-08-wood-prepped.jpg" width="400">

## 2026-12-12
- Cut the frame pieces with a back saw. With no workbench, I used a log as a sawing and drilling block.

<img src="images/2026-12-12-workbench.jpg" width="250">

- Hand-cut pieces came out uneven, so edges and joints need sanding and shimming to sit flush. There are gaps in the build. Turns out woodworking is much harder than expected.

<img src="images/2026-12-12-inconsistent.jpg" width="250">

- Wood kept splitting when drilling:
    - The spade bit's screw tip wedged the thin 1/2" poplar apart along the grain.
    - Normal drill bit also split wood.
    - Fix: drill holes before cutting pieces out of the board, drill a pilot hole first, and drill from both sides.

<img src="images/2026-12-12-split-wood.jpg" width="250">

- Motor mount:
    - Left the motor's through-bolts alone (they hold the motor together).
    - Had to redesign motor mount method.
    - Motor stands on the base and is held down by a collar: a shelf with a 1 1/2" hole that slides over the 1 3/8" gearbox and presses on the wider square plate.
- Assembled v1 of the frame with the full drive stack.

<img src="images/2026-12-12-build-v1.jpg" width="250">

- Firmware: added a `FAST_TEST` switch for a fast test spin vs. sidereal rate, and updated the sidereal interval to 270,485.38 µs (318,553.6 steps per rev, unrounded). Old file preserved in docs.
- Spin test:
    - 94 µs per step (~30 s per turn) stalled; the motor buzzed without turning because the code jumps straight to full speed with no ramp.
    - Slower setting presumably spins smoothly, will test for sure with camera.
- Next: camera mechanical test (mount the camera and run it with the camera on).

## 2026-12-14
- Camera mechanical test: mounted the camera on the tracker.

<img src="images/2026-12-14-build-v1-with-camera.jpg" width="250">

- Failure: the camera's weight turns the rod down toward gravity while the motor shaft stays still, so a coupler (or multiple) is slipping.
    - Cause: the couplers' cheap set screws strip at the hex socket before they can be tightened hard enough to grip the round rod.
    - The camera can't simply be balanced over the rod: the rod points at Polaris and the camera points at the target, so some off-center load is unavoidable.
- Plan (suggested by Claude): file flats on the rod under every set screw so the screws push on a flat face instead of a curve, and possibly replace the stripped screws with 12.9 alloy steel set screws.
- Fix: disassembled the drive stack, filed a flat on the rod at the screw where it was slipping, then reassembled with the screws seated on the flat. Appears only one spot was slipping.
    - Note: the flex coupler twists slightly under load (torsional wind-up). With the camera's steady pull it winds up once at setup and then holds, so it should be fine. The night sky test will confirm.
- Specs: the completed build weighs 1,434 g (1.43 kg / 3.2 lb), including the power bank and cables, without the camera.

<img src="images/2026-12-14-filed.jpg" width="250">

- Result: the rod no longer slips under the camera's weight.
- Specs: completed build weighs 1,434 g (incl. power bank and cables); with the 7D body (893 g) and heaviest lens (~575 g), the total load is ~2.95 kg (6.5 lb).
- Tripod: the current tripod may be too light to hold this steady, especially tilted toward Polaris. A SmallRig CT-10 (rated 15 kg / 33 lb) is on the way for Christmas.
- Next: night sky test at sidereal rate (`FAST_TEST` = 0).