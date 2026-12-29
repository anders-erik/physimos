#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "tusb.h" // directory: $PHYSIMOS_ROOT_DIR/src/pico/pico_sdk/pico-sdk/lib/tinyusb/src/
#include "hardware/pwm.h"

// #include "hid.h"
// #include "hid_device.h"


// GPIO
#define F13_PIN 1
#define F14_PIN 2
#define F15_PIN 3
#define F16_PIN 4
// #define READ_PIN 16
#define LED_PIN 15

// TinyUSB
#define REPORT_ID_KEYBOARD 1
#define CTRL_KEYCODE 0x01
#define F13_KEYCODE 0x68
#define F14_KEYCODE 0x69
#define F15_KEYCODE 0x6a
#define F16_KEYCODE 0x6b
#define A_KEYCODE 0x04

struct FKey
{
    unsigned int pin;
    uint8_t keycode;
    const char* name;

    bool stable_state = false;
    bool candidate_state = false;
    uint8_t candidate_samples = 0;

    FKey(unsigned int _pin, uint8_t _keycode, const char* _name)
        : pin(_pin), keycode(_keycode), name(_name)
    {
    }

    void init()
    {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
    }

    bool update()
    {
        bool read = gpio_get(pin);

        // Require the raw value to remain unchanged for two 10 ms samples.
        if (read == candidate_state)
        {
            if (candidate_samples < 2)
            {
                ++candidate_samples;
            }
        }
        else
        {
            candidate_state = read;
            candidate_samples = 1;
        }

        if (candidate_samples >= 2 && candidate_state != stable_state)
        {
            stable_state = candidate_state;
            return stable_state;
        }

        return false;
    }
};

volatile bool hid_report_complete = false;

void tud_hid_report_complete_cb(uint8_t instance, uint8_t const* report, uint16_t len)
{
    (void) instance;
    (void) report;
    (void) len;
    hid_report_complete = true;
}

// bool send_hid_keypress(uint8_t keycode)
// {
//     if (!tud_mounted() || !tud_hid_ready())
//     {
//         return false;
//     }

//     uint8_t keycodes[6] = {keycode, 0, 0, 0, 0, 0};
//     // uint8_t keycodes[6] = {CTRL_KEYCODE, keycode, 0, 0, 0, 0};
//     return tud_hid_keyboard_report(0, 0x00, keycodes);
// }

bool send_hid_keypress(uint8_t modifier, uint8_t keycode)
{
    if (!tud_mounted() || !tud_hid_ready())
    {
        return false;
    }

    uint8_t keycodes[6] = {keycode, 0, 0, 0, 0, 0};
    return tud_hid_keyboard_report(0, modifier, keycodes);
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
    FKey fkeys[] = {
        FKey(F13_PIN, F13_KEYCODE, "F13"),
        FKey(F14_PIN, F14_KEYCODE, "F14"),
        FKey(F15_PIN, F15_KEYCODE, "F15"),
        FKey(F16_PIN, F16_KEYCODE, "F16")
    };

    for (size_t i = 0; i < sizeof(fkeys) / sizeof(fkeys[0]); ++i)
    {
        fkeys[i].init();
    }

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    tusb_init();
    stdio_init_all();

    bool press_pending = false;

    sleep_us(1);

    while (true)
    {
        gpio_put(LED_PIN, true); // power on led

        tud_task();

        for (size_t i = 0; i < sizeof(fkeys) / sizeof(fkeys[0]); ++i)
        {
            if (fkeys[i].update() && !press_pending)
            {
                printf("%s rising edge detected\n", fkeys[i].name);
                hid_report_complete = false;
                press_pending = send_hid_keypress(CTRL_KEYCODE, fkeys[i].keycode);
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
