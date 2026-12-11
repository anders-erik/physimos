#pragma once

#include "math/vecmat.hh"

struct StringRendererData
{
    Str str;
    f2 pos;
    float font_height;
    float z_value; // z |= [0.0, 1.0]
};


void render_strings(Arr<StringRendererData>& string_render_datas, f2 viewport_size);
