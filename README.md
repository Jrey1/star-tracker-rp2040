# star-tracker-rp2040

A motorized equatorial star tracker for long-exposure astrophotography, built
from scratch around an Adafruit Feather RP2040. Firmware is written in C using
the pico-sdk.

## Why
Star trackers are a massive aid to astrophotography. Without tracking, the
Earth's rotation smears stars into trails. With an 85 mm lens on an APS-C
camera, exposures are limited to just a few seconds before stars visibly
trail. A tracker rotates the camera in step with the sky, so exposures of 30
to 120 seconds come out sharp, collecting 10 to 50x more light per frame.

## Goals
**Core (v1)**
- Rotate the camera at the sidereal rate (one turn per 23 h 56 m)
- Round stars in 60 s exposures at 85 mm
- Measure tracking accuracy with a bench test and real sky images

**Next (v2)**
- PIO-based step generation with a fractional-rate accumulator
- TMC2209 configuration over UART (microstepping, current)
- Accelerometer-based polar alignment assist (Prop-Maker FeatherWing)
- Camera intervalometer with dithering

## Hardware
- Adafruit Feather RP2040
- BIGTREETECH TMC2209 stepper driver
- StepperOnline 17HS19-1684S-PG100 (NEMA 17, 99.05:1 planetary gearbox)
- 8 mm shaft on two KFL08 bearings, flexible coupling to the gearbox
- Adafruit Prop-Maker FeatherWing (planned, for tilt sensing)

## Status
- [x] Toolchain set up, blink running on the Feather
- [ ] Driver + motor bench test
- [ ] Mechanical build
- [ ] First tracked photos

## Docs
- [References](docs/references.md)
- [Dev log](docs/devlog.md)