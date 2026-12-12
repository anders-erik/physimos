#pragma once

#include "math/vecmat.hh"


struct CharRenderingData
{

};

struct StringRendererData
{
    Str str = "default_string";
    f2 pos = {100.0f, 100.0f};
    float z_value = 0.0f; // z |= [0.0, 1.0]
};


void render_strings(Arr<StringRendererData>& string_render_datas, f2 viewport_size);
