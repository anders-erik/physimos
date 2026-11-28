#pragma once

#include "lib/pixel_buffer.hh"
#include "lib/clock.hh"

#include "wl-defs.hh"
#include "wl-objects.hh"
#include "wl-surfaces.hh"

#define WAYLAND_DEFAULT_CONTENT_SIZE {640, 480}

/** Data used to initialize a Wayland instance. */
struct WaylandConfig
{
    int width = 640;
    int height = 480;
    WaylandRenderingType rendering_type = WaylandRenderingType::SWR;
    Str window_title = "Wayland Window!";
};


struct Wayland
{
private:
    bool has_been_initialized = false;
public:
    Stopwatch stopwatch;

    /* Wayland Objects */
    WL_Core core;
    /* Wayland Output */
    WL_Output output;
    /* XDG Objects */
    WL_XDG xdg;
    /* Surface handler*/
    WL_Surfaces surfaces;
    /* Object to handle the cursor image */
    WL_Cursor cursor;
    /* Input*/
    WL_Input input;

    int running = 1;

    Wayland() {}
    // Wayland(i2 dims);
    Wayland(WaylandConfig config);
    ~Wayland();

    void connect_compositor();
    void init(WaylandConfig config);
    void run(); // transfer process execution into wayland object
    Arr<HID::Input> get_new_input_events(); // returns a copy all buffered events and clears the wayland buffer    
    void close();
    void destroy(); // destroy framebuffer & disconnect from compositor
    
    bool frame_step(); // renders current frame, process queued events, and returns true if new frame will begin, or false if exit-input detected
    bool set_size(); /** Sets new size if resize-flag detected, else nothing will happen. Returns 'true' if resized, 'false' otherwise. */
    i2 get_size();
    PixelBuffer get_content_buffer();

    bool content_surface_is_busy();
};


