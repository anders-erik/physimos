
#pragma once

#include "lib/arr.hh"

#include "io/hid/input.hh"
#include "ui/ui4/ui.hh"

#include "rend/sw/swrend.hh"

#include "piano_ui_defs.hh"
#include "uic/uic_piano.hh"
#include "uic/uic_song.hh"


/** 
    The ui of the piano app.
    Controls the UI backend and renders using SWR::renderer for rendering.
*/
class PianoUI
{

public:

    UI ui;
    SWR::Renderer renderer;

    UIC_piano uic_piano;
    UIC_Song uic_song;

    UINode* label_node_1 = nullptr; // child of the root ui node

    f64 bound_f64 = 1.0;
    f64 bound_f64_A = 1.0;
    f64 bound_f64_B = 1.0;
    Str bound_str = "bound_str";

    PianoUI()
    {
    }

    PianoUI(PianoApp* _piano_app, PixelBuffer _pixel_buffer)
    {
        init(_piano_app, _pixel_buffer);
    }

    void init(PianoApp* _piano_app, PixelBuffer _pixel_buffer);

    void new_frame_buffer(PixelBuffer new_pixel_buffer)
    {
        renderer.set_buffer(new_pixel_buffer);
        ui.root.box.size = {new_pixel_buffer.w, new_pixel_buffer.h};
    }

    void render_ui_node(UINode* _node);
    void render();

    bool contains_pointer_pos(d2 _pointer_pos)
    {
        return (ui.get_element_at_pos(_pointer_pos) == nullptr) ? false : true;
    }
};
