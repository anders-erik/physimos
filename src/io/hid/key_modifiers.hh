#pragma once

#include "lib/print.hh"
#include "lib/defs.hh"

#define HID_ZERO            0x00
#define HID_SHIFT           0x01
#define HID_CTRL            0x02
#define HID_ALT             0x04
#define HID_SHIFT_CTRL      HID_SHIFT | HID_CTRL
#define HID_SHIFT_ALT       HID_SHIFT | HID_ALT
#define HID_ALT_CTRL        HID_ALT   | HID_CTRL
#define HID_SHIFT_ALT_CTRL  HID_SHIFT | HID_ALT | HID_CTRL


struct KeyModifierState
{
    u64 bitfield = HID_ZERO;

    void press(u64 bits)    { bitfield |= bits; }
    void release(u64 bits)  { bitfield &= ~bits; }
    bool is(u64 bits)       { return bits == bitfield ? true : false; }
    bool has(u64 bits)       { return (bits && bitfield) > 0 ? true : false; } // NOTE: Not properly tested!

    void print()
    {
        Print::buf("KeyModifierState = ");

        Str str;

        switch (bitfield)
        {
            case HID_SHIFT         :    str += "HID_SHIFT         ";     break;
            case HID_CTRL          :    str += "HID_CTRL          ";     break;
            case HID_ALT           :    str += "HID_ALT           ";     break;
            case HID_SHIFT_CTRL    :    str += "HID_SHIFT_CTRL    ";     break;
            case HID_SHIFT_ALT     :    str += "HID_SHIFT_ALT     ";     break;
            case HID_ALT_CTRL      :    str += "HID_ALT_CTRL      ";     break;
            case HID_SHIFT_ALT_CTRL:    str += "HID_SHIFT_ALT_CTRL";     break;
            default:break;
        }

        Print::ln(str);
    }
};