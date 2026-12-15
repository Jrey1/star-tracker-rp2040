# star-tracker-rp2040

A motorized equatorial star tracker for long-exposure astrophotography, built
from scratch around an Adafruit Feather RP2040. Firmware is written in C using
the pico-sdk.

## Why
Star trackers are a massive aid to astrophotography. Without tracking, the
Earth's rotation smears stars into trails. With an 85mm lens on an APS-C
camera, exposures are limited to just a few seconds before stars visibly
trail. A tracker rotates the camera in step with the sky, so exposures of 30
to 120 seconds come out sharp, collecting 10 to 50x more light per frame.

The camera is a Canon 7D, whose APS-C sensor has a 1.6x crop factor. That
gives 85mm the field of view of about 136mm on full frame, and 250mm the
field of view of about 400mm.

Since starting the project I also picked up a 55-250mm lens. Tracking matters
even more at long focal lengths. At 250mm, untracked exposures are limited to
about a second. The trade-off is that every error is magnified, so polar
alignment and tracking accuracy have to be much tighter, which makes 250mm a
good stress test for the tracker.

## What it does
A compact, battery-powered tracker that mounts on a standard camera tripod and
carries a DSLR. Once aimed at the celestial pole, it rotates the camera at
exactly the rate the sky turns, so stars stay still in long exposures.

## Goals
- [x] Rotate the camera at the sidereal rate (one turn per 23 h 56 m), with each step scheduled against absolute time so timing errors never accumulate
- [x] Carry a DSLR + lens on a standard 1/4"-20 tripod mount
- [ ] Round stars in 60 s+ exposures at 85 mm
- [ ] Hours of continuous tracking on a USB-C power bank
- [ ] Measure tracking accuracy with a bench test and real sky images

## Specs
| | |
|---|---|
| Tracker weight | 1,434 g (incl. power bank and cables) |
| Camera (Canon 7D body) | 893 g |
| Heaviest lens (EF-S 15-85) | ~575 g |
| Total load | ~2.95 kg (6.5 lb) |
| Recommended tripod rating | 6–9 kg (13–20 lb) or higher, no counterweight (2–3× load to cover the tilt toward Polaris) |
| Tracking rate | sidereal, 270,485.38 µs per microstep |
| Step size | 0.00113° (4.07 arcsec) per microstep |

## Hardware
- Adafruit Feather RP2040 (on a FeatherWing Tripler)
- Adafruit TMC2209 stepper driver breakout (#6121)
- Adafruit USB-C Power Delivery Switchable breakout (#5991), set to 12 V from a
  USB-C PD power bank
- StepperOnline 17HS19-1684S-PG100 (NEMA 17, 99.548:1 planetary gearbox)
- 8 mm shaft on two KFL08 flange bearings, flexible coupler to the gearbox
- INNOREL C19 ball head for the camera
- Hand-built poplar frame

## Wiring
The TMC2209 plugs directly into a FeatherWing Tripler slot; no jumper wires.

| TMC2209 | Feather pin | Use |
|---|---|---|
| VDD | 3.3V | Logic power |
| GND | GND | Ground |
| DIR | A0 (GPIO 26) | Direction |
| STEP | A1 (GPIO 27) | Step pulses |
| MS1 | A2 (GPIO 28) | Microstep select (high) |
| MS2 | A3 (GPIO 29) | Microstep select (high) |
| DIAG | GPIO 24 | Unused (input) |
| INDEX | GPIO 25 | Unused (input) |
| UART | SCK (GPIO 18) | Unused (input) |
| EN | MO (GPIO 19) | Enable (low = on) |

Motor: green 1B, black 1A, red 2A, blue 2B. Power: USB-C PD board at 12 V → driver ⊕/⊖.

## Status
- [x] Toolchain set up, blink running on the Feather
- [x] Driver + motor bench test
- [x] Sidereal-rate test
- [x] Mechanical build
- [ ] First tracked photos

## Docs
- [References](docs/references.md)
- [Dev log](docs/devlog.md)
- [Design math](docs/design-math.md)

## Acknowledgments
Design planning and debugging assisted by Claude (Anthropic).