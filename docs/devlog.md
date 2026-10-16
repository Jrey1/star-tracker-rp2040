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
