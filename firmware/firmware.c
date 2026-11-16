#include <stdio.h>
#include "pico/stdlib.h"

#define LED_PIN PICO_DEFAULT_LED_PIN // pin 13

#define STEP_PIN 24
#define DIR_PIN 25
#define EN_PIN 18 // SCK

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

    // blink LED
    while (true) {
        
        gpio_put(LED_PIN, 1); // pin high -> on
        gpio_put(STEP_PIN, 1); // pulse motor (move)

        sleep_us(500); // wait 500 micro seconds

        gpio_put(LED_PIN, 0); // pin low -> off
        gpio_put(STEP_PIN, 0); // end of pulse

        sleep_us(500); // wait
    } // turns at about 1/4 rotation per 75s
}
