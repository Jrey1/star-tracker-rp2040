#include <stdio.h>
#include "pico/stdlib.h"

#define LED_PIN PICO_DEFAULT_LED_PIN // pin 13

#define DIR_PIN 26 // A0
#define STEP_PIN 27 // A1
#define MS1_PIN 28 // A2
#define MS2_PIN 29 // A3
#define EN_PIN 19 // MO

#define FAST_TEST 0   // 1 = fast test spin, 0 = sidereal

#if FAST_TEST
#define STEP_INTERVAL_US 250.0       // ~1 turn per 2.7 min, for testing
#else
// 86164.09 s (sidereal day) / 318,553.6 steps per rev (200 × 16 × 99.548)
#define STEP_INTERVAL_US 270485.38
#endif

int main()
{
    stdio_init_all();

    // both high = 1/16 microstep
    gpio_init(MS1_PIN);
    gpio_init(MS2_PIN);
    gpio_put(MS1_PIN, 1);
    gpio_put(MS2_PIN, 1);
    gpio_set_dir(MS1_PIN, GPIO_OUT);
    gpio_set_dir(MS2_PIN, GPIO_OUT);

    // setup pins and direction (output)
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(STEP_PIN);
    gpio_set_dir(STEP_PIN, GPIO_OUT);

    gpio_init(DIR_PIN);
    gpio_set_dir(DIR_PIN, GPIO_OUT);

    gpio_init(EN_PIN);
    gpio_set_dir(EN_PIN, GPIO_OUT);


    // set pin states
    gpio_put(EN_PIN, 0); // EN low = driver on
    gpio_put(DIR_PIN, 0); // low = counter clockwise

    // set up clock. using run time to avoid rounding errors and propagation delays from adding up over time
    absolute_time_t start = get_absolute_time(); // save start time
    uint64_t n = 0; // step counter

    // turns at sidereal-rate, about 3.7 steps/s
    while (true) {
        uint64_t target_us = (uint64_t)(n * STEP_INTERVAL_US); // get target time, next step time = (next step * interval length)
        sleep_until(delayed_by_us(start, target_us)); // wait until target time

        // step
        gpio_put(LED_PIN, n % 2); // toggle LED each step
        gpio_put(STEP_PIN, 1); // pulse motor (move)

        sleep_us(10); // wait 10 micro seconds, just need quick pulse

        gpio_put(STEP_PIN, 0); // end of pulse

        n++; // inc step counter

    }
}