#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "tusb.h" // directory: $PHYSIMOS_ROOT_DIR/src/pico/pico_sdk/pico-sdk/lib/tinyusb/src/
#include "hardware/pwm.h"
// #include "hid.h"
// #include "hid_device.h"


#define READ_PIN 4
#define WRITE_PIN 3

int main()
{
    gpio_init(READ_PIN);
    gpio_set_dir(READ_PIN, GPIO_IN);
    gpio_init(WRITE_PIN);
    gpio_set_dir(WRITE_PIN, GPIO_OUT);
    // gpio_init(15);
    // gpio_set_dir(15, GPIO_OUT);

    // gpio_put(15, true);

    // tusb_init();
    // stdio_init_all();


    // sleep_us(1);

    bool read_value = false;

    while (true)
    {
        sleep_ms(100);

        read_value = gpio_get(READ_PIN);
        gpio_put(WRITE_PIN, read_value);
        // gpio_put(WRITE_PIN, true);

        // sleep_ms(100);

        // read_value = gpio_get(READ_PIN);
        // gpio_put(WRITE_PIN, read_value);
        // gpio_put(WRITE_PIN, false);
    }
}
