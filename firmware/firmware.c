#include <stdio.h>
#include "pico/stdlib.h"

#define LED_PIN PICO_DEFAULT_LED_PIN // pin 13

int main()
{
    stdio_init_all();

    // setup LED pin and direction (output)
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    // blink LED
    while (true) {
        gpio_put(LED_PIN, 1); // pin high -> on
        sleep_ms(500); // wait half second
        gpio_put(LED_PIN, 0); // pin low -> off
        sleep_ms(500); // wait
    }
}
