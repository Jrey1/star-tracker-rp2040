#include <stdio.h>
#include "pico/stdlib.h"

#define LED_PIN PICO_DEFAULT_LED_PIN // pin 13

#define STEP_PIN 24
#define DIR_PIN 25
#define EN_PIN 18 // SCK

// 86164.09s (sidereal day) / 318,554 steps per rev (200 × 16 × 99.548)
#define STEP_INTERVAL_US 270484.46

int main()
{
    stdio_init_all();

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

