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
- Next: check motor temperature over a long run, measure the actual gear ratio, then write the sidereal-rate firmware.

<img src="images/2026-11-16-bench-wiring.jpg" width="400">
