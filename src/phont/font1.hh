#pragma once

/**
    FONT1

    Hand drawn bitmap font. Bitmaps are loaded from resources/ui/font/...

 */

#include "lib/bitmap.hh"

namespace Font1
{

extern Bitmap& get_80x15000();
extern Bitmap& get_12x2300();
extern Bitmap& get_12x2300_RGBA();


extern Bitmap get_char(uint8_t _character);
extern Bitmap get_char_12x23(uint8_t _character);
extern Bitmap get_char_12x23_RGBA(uint8_t _character);

}