#pragma once

#include "lib/print.hh"
#include "lib/bitfield.hh"
#include "lib/defs.hh"




namespace HID
{

enum Key
{

};

struct ModKeys : public Bitfield<u8>
{
    enum Key
    {
        Shift           = 0x01,
        Ctrl            = 0x02,
        Alt             = 0x04,
        Shift_Ctrl      = Shift | Ctrl,
        Shift_Alt       = Shift | Alt,
        Alt_Ctrl        = Alt | Ctrl,
        Shift_Alt_Ctrl  = Shift | Alt | Ctrl,
    };


    void print()
    {
        Print::buf("HID::ModKeys = ");

        Str str;

        switch (bits)
        {
            case Shift         :    str += "Shift     "     ;   break;
            case Ctrl          :    str += "Ctrl      "     ;   break;
            case Alt           :    str += "Alt       "     ;   break;
            case Shift_Ctrl    :    str += "Shift_Ctrl"     ;   break;
            case Shift_Alt     :    str += "Shift_Alt     " ;   break;
            case Alt_Ctrl      :    str += "Alt_Ctrl      " ;   break;
            case Shift_Alt_Ctrl:    str += "Shift_Alt_Ctrl" ;   break;
            default:break;
        }

        Print::ln(str);
    }
};
};


#define HID_ZERO            0x00
#define HID_SHIFT           0x01
#define HID_CTRL            0x02
#define HID_ALT             0x04
#define HID_SHIFT_CTRL      HID_SHIFT | HID_CTRL
#define HID_SHIFT_ALT       HID_SHIFT | HID_ALT
#define HID_ALT_CTRL        HID_ALT   | HID_CTRL
#define HID_SHIFT_ALT_CTRL  HID_SHIFT | HID_ALT | HID_CTRL

namespace HID
{
    enum class ModifyerKey : u8
    {
        Shift   = 0x01,
        Ctrl    = 0x02,
        Alt     = 0x04,
    };
};

struct KeyModifierState
{
    u8 bitfield = HID_ZERO;

    void press(u8 bits)    { bitfield |= bits; }
    void release(u8 bits)  { bitfield &= ~bits; }
    bool is(u8 bits)       { return bits == bitfield ? true : false; }
    bool has(u8 bits)       { return (bits && bitfield) > 0 ? true : false; } // NOTE: Not properly tested!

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