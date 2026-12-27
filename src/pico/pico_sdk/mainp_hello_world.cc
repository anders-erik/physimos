#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "tusb.h" // directory: $PHYSIMOS_ROOT_DIR/src/pico/pico_sdk/pico-sdk/lib/tinyusb/src/
#include "hardware/pwm.h"
// #include "hid.h"
// #include "hid_device.h"


#define REPORT_ID_KEYBOARD 1
#define READ_PIN 16
#define WRITE_PIN 15
#define F13_KEYCODE 0x68

void send_hid_keypress(uint8_t keycode)
{
    uint8_t keycodes[6] = {keycode, 0, 0, 0, 0, 0};
    tud_hid_keyboard_report(REPORT_ID_KEYBOARD, 0x00, keycodes);
    
    sleep_ms(50);
    
    // Send key release
    uint8_t empty_keycodes[6] = {0, 0, 0, 0, 0, 0};
    tud_hid_keyboard_report(REPORT_ID_KEYBOARD, 0, empty_keycodes);
}

int main()
{
    gpio_init(READ_PIN);
    gpio_set_dir(READ_PIN, GPIO_IN);
    // gpio_pull_down(READ_PIN);

    gpio_init(WRITE_PIN);
    gpio_set_dir(WRITE_PIN, GPIO_OUT);
    // gpio_init(15);
    // gpio_set_dir(15, GPIO_OUT);

    // gpio_put(15, true);

    tusb_init();
    stdio_init_all();


    // sleep_us(1);

    bool read_value = false;
    bool previous_state = false;

    sleep_us(1);

    while (true)
    {
        tud_task();

        sleep_ms(10);

        read_value = gpio_get(READ_PIN);
        gpio_put(WRITE_PIN, read_value);

        // sleep_ms(500);

        // read_value = gpio_get(READ_PIN);
        // gpio_put(WRITE_PIN, read_value);
        
        // Detect rising edge (button press)
        // if (read_value && !previous_state)
        // {
        //     printf("READ_PIN rising edge detected\n");
        //     send_hid_keypress(F13_KEYCODE);
        // }
        
        // previous_state = read_value;
        // gpio_put(WRITE_PIN, true);

        // report_usb();

        // sleep_ms(100);

        // read_value = gpio_get(READ_PIN);
        // gpio_put(WRITE_PIN, read_value);
        // gpio_put(WRITE_PIN, false);
    }
}
