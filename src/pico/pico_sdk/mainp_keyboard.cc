#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "tusb.h" // directory: $PHYSIMOS_ROOT_DIR/src/pico/pico_sdk/pico-sdk/lib/tinyusb/src/
#include "hardware/pwm.h"

// #include "hid.h"
// #include "hid_device.h"


// GPIO
#define F13_PIN 16
// #define READ_PIN 16
#define LED_PIN 15

// TinyUSB
#define REPORT_ID_KEYBOARD 1
#define F13_KEYCODE 0x68
#define F14_KEYCODE 0x69
#define A_KEYCODE 0x04

volatile bool hid_report_complete = false;

void tud_hid_report_complete_cb(uint8_t instance, uint8_t const* report, uint16_t len)
{
    (void) instance;
    (void) report;
    (void) len;
    hid_report_complete = true;
}

bool send_hid_keypress(uint8_t keycode)
{
    if (!tud_mounted() || !tud_hid_ready())
    {
        return false;
    }

    uint8_t keycodes[6] = {keycode, 0, 0, 0, 0, 0};
    return tud_hid_keyboard_report(0, 0x00, keycodes);
}

bool send_hid_release()
{
    if (!tud_mounted() || !tud_hid_ready())
    {
        return false;
    }

    uint8_t empty_keycodes[6] = {0, 0, 0, 0, 0, 0};
    return tud_hid_keyboard_report(0, 0x00, empty_keycodes);
}

int main()
{
    gpio_init(F13_PIN);
    gpio_set_dir(F13_PIN, GPIO_IN);

    // gpio_init(READ_PIN);
    // gpio_set_dir(READ_PIN, GPIO_IN);
    // gpio_pull_down(READ_PIN);

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    // gpio_init(15);
    // gpio_set_dir(15, GPIO_OUT);

    // gpio_put(15, true);

    tusb_init();
    stdio_init_all();


    // sleep_us(1);

    bool read_value = false;
    bool stable_state = false;
    bool candidate_state = false;
    bool press_pending = false;
    uint8_t candidate_samples = 0;

    sleep_us(1);

    while (true)
    {
        tud_task();

        read_value = gpio_get(F13_PIN);
        gpio_put(LED_PIN, read_value);

        // Require the raw value to remain unchanged for two 10 ms samples.
        if (read_value == candidate_state)
        {
            if (candidate_samples < 2)
            {
                ++candidate_samples;
            }
        }
        else
        {
            candidate_state = read_value;
            candidate_samples = 1;
        }

        if (candidate_samples >= 2 && candidate_state != stable_state)
        {
            stable_state = candidate_state;

            // Send A only after READ_PIN is stably true.
            if (stable_state && !press_pending)
            {
                printf("READ_PIN rising edge detected\n");
                hid_report_complete = false;
                // press_pending = send_hid_keypress(A_KEYCODE);
                press_pending = send_hid_keypress(F13_KEYCODE);
                // press_pending = send_hid_keypress(F14_KEYCODE);
            }
        }

        // Release only after the TinyUSB press report is complete.
        if (press_pending && hid_report_complete)
        {
            hid_report_complete = false;
            if (send_hid_release())
            {
                press_pending = false;
            }
        }

        sleep_ms(10);
    }
}
