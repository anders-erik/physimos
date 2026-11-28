#include <unistd.h>

#include <linux/input-event-codes.h>

#include "lib/str_util.hh"
#include "math/vec.hh"

#include "wl-callbacks.hh"
#include "wayland.hh"
#include "wl-objects.hh"


static bool callback_log_enabled = false;


void
display_error(void *data, struct wl_display *wl_display, void *object_id, uint32_t code, const char *message)
{
    if(callback_log_enabled) Print::ln("callback: display_error");
}
void
display_delete_id(void *data, struct wl_display *wl_display, uint32_t id)
{
    if(callback_log_enabled) Print::ln("callback: display_delete_id");
}


void
registry_global(void *data, struct wl_registry *wl_registry,
        uint32_t name, const char *interface, uint32_t version)
{
    if(callback_log_enabled) Print::ln("callback: registry_global");

    Wayland *wayland = (Wayland*)data;

    // printf("%s \n", interface);

    if (strcmp(interface, wl_shm_interface.name) == 0)
    {
        // state->surfaces.window.fb.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        // state->surfaces.content.fb.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        // state->surfaces.test.fb.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        // state->surfaces.egl.fb.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        // wayland->surfaces.pool.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        wayland->cursor.pool.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        wayland->surfaces.decorations.pool.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
        wayland->surfaces.swr.pool.wl_shm = (wl_shm *)wl_registry_bind(wl_registry, name, &wl_shm_interface, 1);
    }
    else if (strcmp(interface, wl_compositor_interface.name) == 0)
    {
        wayland->core.compositor = (wl_compositor *)wl_registry_bind(wl_registry, name, &wl_compositor_interface, 4);
    }
    else if (strcmp(interface, wl_subcompositor_interface.name) == 0)
    {
        wayland->core.subcompositor = (wl_subcompositor *)wl_registry_bind(wl_registry, name, &wl_subcompositor_interface, 1);
    }
    else if (strcmp(interface, wl_output_interface.name) == 0)
    // else if(strcmp(interface, "wl_output") == 0)
    {
        wayland->output.output = (wl_output *)wl_registry_bind(wl_registry, name, &wl_output_interface, 1);
        if (!wayland->output.output)
        {
            printf("Failed to bind wl_output.\n");
            return;
        }
    }
    else if (strcmp(interface, xdg_wm_base_interface.name) == 0)
    {
        wayland->xdg.wm_base = (xdg_wm_base *)wl_registry_bind(wl_registry, name, &xdg_wm_base_interface, 1);
    }
    else if (strcmp(interface, wl_seat_interface.name) == 0)
    {
        wayland->input.seat = (wl_seat *)wl_registry_bind(wl_registry, name, &wl_seat_interface, 1);
    }
}

void registry_global_remove(
    void *data,
    struct wl_registry *registry,
    uint32_t name)
{
    if(callback_log_enabled) Print::ln("callback: registry_global_remove");
    // printf("global removed: %u\n", name);
}


void callback_done(  void *data,
		    struct wl_callback *wl_callback,
		    uint32_t callback_data)
{
    Wayland* wayland = (Wayland*) data;

    wayland->stopwatch.stop_and_print_ms();
    Print::ln("Callback done!");

    wl_callback_destroy(wl_callback);
    // wl_callback = wl_surface_frame(wayland->surfaces.opengl.wl_surface);
    wl_callback_add_listener(wl_callback, &wayland->surfaces.opengl.callback_listener, wayland);

    wayland->stopwatch.start();
}


extern void
output_geometry(void *data, wl_output *wl_output, int32_t x, int32_t y, int32_t physical_width, int32_t physical_height, int32_t subpixel, const char *make, const char *model, int32_t transform)
{
    if(callback_log_enabled) Print::ln("Callback: output_geometry");

    // Print::ln("Output Geometry callback!");
}
extern void
output_mode(void *data, wl_output *wl_output, uint32_t flags, int32_t width, int32_t height, int32_t refresh)
{
    if(callback_log_enabled) Print::ln("Callback: output_mode");

    Wayland* wayland = (Wayland*) data;


    Print::buf(Str::SI(width));
    Print::buf(", ");
    Print::buf(Str::SI(height));
    Print::buf(", ");
    Print::buf(Str::SI(refresh / 1000));
    Print::buf("\n");

    wayland->output.width = width;
    wayland->output.height = height;
    wayland->output.refresh_rate = refresh;

    // if ((flags & WL_OUTPUT_MODE_CURRENT) == 0)
    // {
    //     return;
    // }

    // size_t index = (size_t) data;
    // struct output_info* info = &outputs.values[index];

    // info->width = width;
    // info->height = height;
    // info->refresh = refresh;
}
extern void
output_done(void *data, wl_output *wl_output)
{
    if(callback_log_enabled) Print::ln("Callback: output_done");
    // Print::ln("Output Done callback!");
}
extern void
output_scale(void *data, wl_output *wl_output, int32_t factor)
{
    if(callback_log_enabled) Print::ln("Callback: output_scale");
    // Print::ln("Output scale callback!");
}
extern void
output_name(void *data, wl_output *wl_output, const char *name)
{
    if(callback_log_enabled) Print::ln("Callback: output_name");

    Wayland* wayland = (Wayland*) data;

    // Print::ln("Output Name callback!");

    Str output_name = name;
    Print::buf("Output name: ");
    Print::ln(output_name);

    // size_t index = (size_t) data;
    // struct output_info* info = &outputs.values[index];

    // size_t len = strlen(name) + 1;
    // info->name = malloc(len);
    // strncpy(info->name, name, len);
}
extern void
output_description(void *data, wl_output *wl_output, const char *description)
{
    if(callback_log_enabled) Print::ln("Callback: output_description");
    // Print::ln("Output description callback!");
}


void wl_buffer_release(void *data, struct wl_buffer *wl_buffer)
{
    if(callback_log_enabled) Print::ln("Callback: wl_buffer_release");

    Wayland *wayland = (Wayland*)data;
    // Print::ln("wl_buffer_destroy!");
    /* Sent by the compositor when it's no longer using this buffer */
    // wl_buffer_destroy(wl_buffer);


    // Print::buf("wl_buffer released: ");
    // Print::ln(StrUtil::ptr_to_hex(wl_buffer));
    // Print::buf("wl_buffer window : ");
    // Print::ln(StrUtil::ptr_to_hex(state->surfaces.window.buffer));
    // Print::buf("wl_buffer content: ");
    // Print::ln(StrUtil::ptr_to_hex(state->surfaces.content.buffer));
    // Print::buf("wl_buffer test  : ");
    // Print::ln(StrUtil::ptr_to_hex(state->surfaces.test.buffer));

    if(wl_buffer == wayland->surfaces.decorations.surface.buffer)
    {
        // Print::ln("Window buffer released!");
        wayland->surfaces.decorations.surface.surface_is_busy = false;
    }
    else if(wl_buffer == wayland->surfaces.swr.surface.buffer)
    {
        // Print::ln("Content buffer released!");
        wayland->surfaces.swr.surface.surface_is_busy = false;
    }
    // else if(wl_buffer == wayland->surfaces.opengl.surface.buffer)
    // {
    //     // Print::ln("OpenGL buffer released!");
    //     wayland->surfaces.opengl.surface.surface_is_busy = false;
    // }
    else
    {
        Print::ln("Unknown buffer released!");
    }

    
}


void seat_capabilities(
    void *data,
    struct wl_seat *seat,
    uint32_t capabilities)
{
    if(callback_log_enabled) Print::ln("Callback: seat_capabilities");

    Wayland *wayland = (Wayland*)data;

    if (capabilities & WL_SEAT_CAPABILITY_POINTER)
    {
        wayland->input.pointer = wl_seat_get_pointer(seat);
        wl_pointer_add_listener(wayland->input.pointer, &wayland->input.pointer_listener, data);
    }

    if (capabilities & WL_SEAT_CAPABILITY_KEYBOARD)
    {
        wayland->input.keyboard = wl_seat_get_keyboard(seat);
        wl_keyboard_add_listener(wayland->input.keyboard,  &wayland->input.keyboard_listener,  data);
    }
}



void keyboard_keymap(
    void *data,
    struct wl_keyboard *keyboard,
    uint32_t format,
    int32_t fd,
    uint32_t size)
{
    if(callback_log_enabled) Print::ln("Callback: keyboard_keymap");
    close(fd);  // Important: compositor gives you an FD
}

void keyboard_enter(
    void *data,
    struct wl_keyboard *keyboard,
    uint32_t serial,
    struct wl_surface *surface,
    struct wl_array *keys)
{
    if(callback_log_enabled) Print::ln("Callback: keyboard_enter");
}

void keyboard_leave(
    void *data,
    struct wl_keyboard *keyboard,
    uint32_t serial,
    struct wl_surface *surface)
{
    if(callback_log_enabled) Print::ln("Callback: keyboard_leave");
}

void keyboard_key(
    void *data,
    struct wl_keyboard *keyboard,
    uint32_t serial,
    uint32_t time,
    uint32_t wlkey,
    uint32_t state)
{
    if(callback_log_enabled) Print::ln("Callback: keyboard_key");

    Wayland *wayland = (Wayland*)data;

    // printf("key: %u, state: %u\n", wlkey, state);

    HID::Keys key;
    HID::KeyButtonAction action = state == 1 ? HID::KeyButtonAction::Press : HID::KeyButtonAction::Release;

    switch (wlkey)
    {
        case 14: key = HID::Keys::Backspace; break;

        case 16: key = HID::Keys::Q; break;
        case 17: key = HID::Keys::W; break;
        case 18: key = HID::Keys::E; break;
        case 19: key = HID::Keys::R; break;
        case 20: key = HID::Keys::T; break;
        case 21: key = HID::Keys::Y; break;
        case 22: key = HID::Keys::U; break;
        case 23: key = HID::Keys::I; break;
        case 24: key = HID::Keys::O; break;
        case 25: key = HID::Keys::P; break;

        case 30: key = HID::Keys::A; break;
        case 31: key = HID::Keys::S; break;
        case 32: key = HID::Keys::D; break;
        case 33: key = HID::Keys::F; break;
        case 34: key = HID::Keys::G; break;
        case 35: key = HID::Keys::H; break;
        case 36: key = HID::Keys::J; break;
        case 37: key = HID::Keys::K; break;
        case 38: key = HID::Keys::L; break;

        case 44: key = HID::Keys::Z; break;
        case 45: key = HID::Keys::X; break;
        case 46: key = HID::Keys::C; break;
        case 47: key = HID::Keys::V; break;
        case 48: key = HID::Keys::B; break;
        case 49: key = HID::Keys::N; break;
        case 50: key = HID::Keys::M; break;

        case 57: key = HID::Keys::Spacebar; break;
    
        default:    break;
    }

    HID::KeyInput key_input = {key, action};
    HID::Input user_input = {   HID::UserInputType::KeyInput, 
                                key_input, 
                                wayland->input.key_modifiers   };
    wayland->input.content_events.push_back(user_input);

    if(wlkey == 1) // Escape
    {
        wayland->running = 0;
        Print::ln("Exit input detected in Wayland lib. State set to not running. Exiting!");
    }
}

void keyboard_modifiers(
    void *data,
    struct wl_keyboard *keyboard,
    uint32_t serial,
    uint32_t mods_depressed,
    uint32_t mods_latched,
    uint32_t mods_locked,
    uint32_t group)
{
    if(callback_log_enabled) Print::ln("Callback: keyboard_modifiers");

    Wayland *wayland = (Wayland*)data;

    // Print::ln("keyboard modifier callback");

    // This is done because the alt presses were triggering two bits (bit # 4 & 13).
    uint8_t mods_depressed_u8 = (uint8_t) mods_depressed;

    // printf("serial: %d, \n  mods_depressed: %d, \n  mods_latched: %d, \n  mods_locked: %d, \n  group: %d, \n", serial, mods_depressed, mods_latched, mods_locked, group);

    // if(mods_depressed_u8 & 0x1)
    //     wayland->input.key_modifiers.shift = true;
    // else
    //     wayland->input.key_modifiers.shift = false;
    
    // if(mods_depressed_u8 & 0x4)
    //     wayland->input.key_modifiers.control = true;
    // else
    //     wayland->input.key_modifiers.control = false;
    
    // if(mods_depressed_u8 & 0x8)
    //     wayland->input.key_modifiers.alt = true;
    // else
    //     wayland->input.key_modifiers.alt = false;

    
    if(mods_depressed_u8 & 0x1)
        wayland->input.key_modifiers.set(HID_SHIFT);
    else
        wayland->input.key_modifiers.unset(HID_SHIFT);
    
    if(mods_depressed_u8 & 0x4)
        wayland->input.key_modifiers.set(HID_CTRL);
    else
        wayland->input.key_modifiers.unset(HID_CTRL);
    
    if(mods_depressed_u8 & 0x8)
        wayland->input.key_modifiers.set(HID_ALT);
    else
        wayland->input.key_modifiers.unset(HID_ALT);
    

    // state->input.key_modifiers.print();
}

void keyboard_repeat_info(
    void *data,
    struct wl_keyboard *keyboard,
    int32_t rate,
    int32_t delay)
{
    if(callback_log_enabled) Print::ln("Callback: keyboard_repeat_info");
}







void
pointer_enter(void *data,
              struct wl_pointer *pointer,
              uint32_t serial,
              struct wl_surface *surface,
              wl_fixed_t x,
              wl_fixed_t y)
{
    if(callback_log_enabled) Print::ln("Callback: pointer_enter");

    Wayland *wayland = (Wayland*)data;

    // Print::buf("Entered surface: ");

    i2 pointer_pos_raw = {  wl_fixed_to_int(x), wl_fixed_to_int(y) };


    wayland->cursor.pointer_on_last_enter = pointer;
    wayland->cursor.serial_on_last_enter = serial;

    if(surface == wayland->surfaces.swr.surface.surface)
    {
        wayland->input.target = WL_Input::Content;
        
        wayland->cursor.set_cursor(WL_Cursor::LeftPointer);
        Print::ln("Content!");
    }
    else if(surface == wayland->surfaces.decorations.surface.surface)
    {
        wayland->input.target = WL_Input::Window;

        wayland->surfaces.decorations.area_previous_frame = wayland->surfaces.decorations.area;
        wayland->surfaces.decorations.area = wayland->surfaces.decorations.get_area(pointer_pos_raw);

        
        wayland->cursor.set_cursor(WL_Cursor::decoration_area_to_cursor_type(wayland->surfaces.decorations.area));

        // switch (wayland->surfaces.decorations.area)
        // {
        // case WLDecorationArea::EdgeRight:
        //         wayland->cursor.set_cursor(WL_Cursor::ResizeEastWest);
        //     break;
        // case WLDecorationArea::EdgeTopLeft:
        //         wayland->cursor.set_cursor(WL_Cursor::ResizeNESW);
        //     break;
        // case WLDecorationArea::EdgeTop:
        //         wayland->cursor.set_cursor(WL_Cursor::ResizeNorthSouth);
        //     break;
        // case WLDecorationArea::EdgeTopRight:
        //         wayland->cursor.set_cursor(WL_Cursor::ResizeNESW);
        //     break;
        // case WLDecorationArea::EdgeBottom:
        //         wayland->cursor.set_cursor(WL_Cursor::ResizeNorthSouth);
        //     break;
        // case WLDecorationArea::Topbar:
        //         wayland->cursor.set_cursor(WL_Cursor::LeftPointer);
        //     break;
        
        // default:
        //         wayland->cursor.set_cursor(WL_Cursor::None);
        //     break;
        // }

        Print::ln("Window!");
    }
    else if(surface == wayland->surfaces.opengl.wl_surface)
    {
        wayland->input.target = WL_Input::EGL;
        Print::ln("EGL!");
        wayland->cursor.set_cursor(WL_Cursor::LeftPointer);
    }
    else
    {
        Print::ln("Entered unknown surface!!");
    }

    

    // pointer_serial = serial;

    

    // wl_pointer_set_cursor(
    //     pointer,
    //     serial,
    //     cursor_surface,
    //     hotspot_x,
    //     hotspot_y
    // );
    // wl_surface_set_user_data(
}

void
pointer_leave(void *data,
              struct wl_pointer *pointer,
              uint32_t serial,
              struct wl_surface *surface)
{
    if(callback_log_enabled) Print::ln("Callback: pointer_leave");

    Wayland *wayland = (Wayland*)data;

    // Print::buf("Left surface:    ");

    if(surface == wayland->surfaces.swr.surface.surface)
    {
        // Print::ln("Content!");
    }
    else if(surface == wayland->surfaces.decorations.surface.surface)
    {
        // Print::ln("Window!");
    }
    else if(surface == wayland->surfaces.opengl.wl_surface)
    {
        // Print::ln("EGL!");
    }
    else
    {
        Print::ln("Left Unknown Surface!!");
    }

    wayland->input.target = WL_Input::None;
}

void
pointer_motion(void *data,
               struct wl_pointer *pointer,
               uint32_t time,
               wl_fixed_t x,
               wl_fixed_t y)
{
    if(callback_log_enabled) Print::ln("Callback: pointer_motion");

    Wayland *wayland = (Wayland*)data;

    // Print::buf("Pointer motion: ");
    // Print::buf("x = ");
    // Print::buf(Str::FL(wayland->input.pointer_pos_window_raw.x, 1, Str::FloatRep::Fixed));
    // Print::buf(", y = ");
    // Print::buf(Str::FL(wayland->input.pointer_pos_window_raw.y, 1, Str::FloatRep::Fixed));
    // Print::buf("\n");

    double px = wl_fixed_to_double(x);
    double py = wl_fixed_to_double(y);

    double win_h = wayland->surfaces.decorations.surface.pixel_buffer.h;
    // d2 pos_window_previous_sane = wayland->input.pointer_pos_window_sane;

    wayland->input.pointer_pos_window_raw  = {px, py};
    wayland->input.pointer_pos_window_sane = {px, -( py - win_h) };

    if(wayland->input.target == WL_Input::Content || wayland->input.target == WL_Input::EGL)
    {
        // Print::ln("Cursor movement in content!");
        // wayland->cursor.set_cursor(WL_Cursor::LeftPointer);

        d2 pos_content_previous_sane = wayland->input.pointer_pos_content_sane;
        wayland->input.pointer_pos_content_sane = {   px,
                                                 - (py - wayland->surfaces.swr.surface.pixel_buffer.h)};

        HID::Input pointer_move_ev = { 
            HID::UserInputType::MouseMove, 
            HID::MouseMovement{ pos_content_previous_sane, wayland->input.pointer_pos_content_sane },
            wayland->input.key_modifiers
        };
        pointer_move_ev.mouse_button_state = wayland->input.mouse_button_state;
        wayland->input.content_events.push_back(pointer_move_ev);
    }
    else if(wayland->input.target == WL_Input::Window)
    {
        wayland->surfaces.decorations.area_previous_frame = wayland->surfaces.decorations.area;
        wayland->surfaces.decorations.area = wayland->surfaces.decorations.get_area({   wayland->input.pointer_pos_window_raw.x, 
                                                                                        wayland->input.pointer_pos_window_raw.y });

        // print_area_name(wayland->surfaces.decorations.area);

        if(wayland->surfaces.decorations.area_previous_frame != wayland->surfaces.decorations.area)
        {
            WL_Cursor::Type cursor_type = WL_Cursor::decoration_area_to_cursor_type(wayland->surfaces.decorations.area);
            wayland->cursor.set_cursor(cursor_type);

        }
        
    }

    
}

void
pointer_button(void *data,
               struct wl_pointer *pointer,
               uint32_t serial,
               uint32_t time,
               uint32_t button,
               uint32_t state)
{
    if(callback_log_enabled) Print::ln("Callback: pointer_button");

    Wayland *wayland = (Wayland*)data;
    // struct client_state *state = (struct client_state*) data;

    // Print::ln(Str::SI(button));
    

    Str btn_name;
    Str btn_action;

    // WEventType event_type = WEventType::MouseClick;
    // WEventButtonAction button_action;
    HID::MouseClick mouse_click;
    
    switch(button)
    {
        case BTN_LEFT:
            btn_name = "BTN_LEFT";
            mouse_click.button = HID::MouseClick::Primary;
            break;

        case BTN_RIGHT:
            btn_name = "BTN_RIGHT";
            mouse_click.button = HID::MouseClick::Secondary;
            break;

         case BTN_MIDDLE:
            btn_name = "BTN_MIDDLE";
            mouse_click.button = HID::MouseClick::Tertiary;
            break;

        default:
            break;
    }

    switch(state)
    {
        case 0:
            btn_action = "release";
            mouse_click.action = HID::MouseButtonAction::Release;
            break;

        case 1:
            btn_action = "press";
            mouse_click.action = HID::MouseButtonAction::Press;
            break;

        default:
            Print::ln("Hold state?");
            break;
    }

    if(btn_action == "release")
    {
        if(mouse_click.button == HID::MouseClick::Primary)
            wayland->input.mouse_button_state.primary_down = false;
        if(mouse_click.button == HID::MouseClick::Secondary)
            wayland->input.mouse_button_state.secondary_down = false;
        if(mouse_click.button == HID::MouseClick::Tertiary)
            wayland->input.mouse_button_state.tertiary_down = false;
    }
    else // hold
    {
        if(mouse_click.button == HID::MouseClick::Primary)
            wayland->input.mouse_button_state.primary_down = true;
        if(mouse_click.button == HID::MouseClick::Secondary)
            wayland->input.mouse_button_state.secondary_down = true;
        if(mouse_click.button == HID::MouseClick::Tertiary)
            wayland->input.mouse_button_state.tertiary_down = true;
    }

    // if(wayland->input.mouse_button_state.tertiary_down)
    //     Print::ln("Tertiary down");
    // else
    //     Print::ln("Tertiary up");

    if(wayland->input.target == WL_Input::Window)
    {
        if(mouse_click.action != HID::MouseButtonAction::Press)
            return;

        // Print::ln(Str::FL(wayland->input.pointer_pos_window_raw.y, 2, Str::FloatRep::Fixed));

        // WL_Decoration::Area area = wayland->surfaces.decorations.get_area({wayland->input.pointer_pos_window_raw.x, wayland->input.pointer_pos_window_raw.y});
        

        switch (wayland->surfaces.decorations.area)
        {
        case WLDecorationArea::TopLeft:
            {
                xdg_toplevel_show_window_menu(wayland->xdg.toplevel, wayland->input.seat, serial, 0, 0);
            }
            break;
        case WLDecorationArea::Topbar:
            {
                xdg_toplevel_move(wayland->xdg.toplevel, wayland->input.seat, serial);
            }
            break;
        case WLDecorationArea::CloseButton:
            {
                // Print::ln("Wayland top right click");
                wayland->running = 0;
            }
            break;
        case WLDecorationArea::MinimizeButton:
            {
                Print::ln("Minimize button clicked!");
                xdg_toplevel_set_minimized(wayland->xdg.toplevel);
            }
            break;
        case WLDecorationArea::MaximizeButton:
            {
                Print::ln("Maximize button clicked!");

                if(wayland->surfaces.decorations.maximized)
                {
                    xdg_toplevel_unset_maximized(wayland->xdg.toplevel);
                }
                else
                {
                    xdg_toplevel_set_maximized(wayland->xdg.toplevel);
                }

            }
            break;
        case WLDecorationArea::EdgeTop:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_TOP);
            }
            break;
        case WLDecorationArea::EdgeTopRight:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_TOP_RIGHT);
            }
            break;
        case WLDecorationArea::EdgeRight:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_RIGHT);
            }
            break;
        case WLDecorationArea::EdgeBottomRight:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM_RIGHT);
            }
            break;
        case WLDecorationArea::EdgeBottom:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM);
            }
            break;
        case WLDecorationArea::EdgeBottomLeft:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM_LEFT);
            }
            break;
        case WLDecorationArea::EdgeLeft:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_LEFT);
            }
            break;
        case WLDecorationArea::EdgeTopLeft:
            {
                xdg_toplevel_resize(wayland->xdg.toplevel, wayland->input.seat, serial, xdg_toplevel_resize_edge::XDG_TOPLEVEL_RESIZE_EDGE_TOP_LEFT);
            }
            break;
        
        default:
            break;
        }

        return;
    }
    else if(wayland->input.target == WL_Input::Content)
    {

        HID::Input pointer_click_ev = { 
            HID::UserInputType::MouseClick, 
            mouse_click,
            wayland->input.key_modifiers
        };
        wayland->input.content_events.push_back(pointer_click_ev);
        // wayland.input.

        // Print::buf("mouse btn: ");
        // Print::buf(btn_name);
        // Print::buf(" ");
        // Print::buf(btn_action);
        // Print::buf("\n");
    }

}

void
pointer_axis(void *data,
             struct wl_pointer *pointer,
             uint32_t time,
             uint32_t axis,
             wl_fixed_t value)
{
    if(callback_log_enabled) Print::ln("Callback: pointer_axis");

    Wayland *wayland = (Wayland*)data;

    HID::ScrollDirection direction;

    if(value > 0)
        direction = HID::ScrollDirection::Down;
    else
        direction = HID::ScrollDirection::Up;
    
    // Print::ln("Axis input");
    // Print::ln(Str::UI(value));

    HID::ScrollInput scroll_input {direction};
    HID::Input user_input = {HID::UserInputType::ScrollInput, scroll_input, wayland->input.key_modifiers};
    wayland->input.content_events.push_back(user_input);
}





void
xdg_wm_base_ping(void *data, struct xdg_wm_base *xdg_wm_base, uint32_t serial)
{
    if(callback_log_enabled) Print::ln("Callback: xdg_wm_base_ping");

    xdg_wm_base_pong(xdg_wm_base, serial);
}



void
xdg_surface_configure(  void *data,
                        struct xdg_surface *xdg_surface,
                        uint32_t serial                     )
{
    if(callback_log_enabled) Print::ln("Callback: xdg_surface_configure");

    // struct client_state *state = (struct client_state *)data;
    xdg_surface_ack_configure(xdg_surface, serial);

    // Print::buf("serial: ");
    // Print::buf(Str::UI(serial));
    // Print::buf("\n");

    // Print::ln("xdg_surface_configure called!");
    // Print::ln("");
    // Print::ln("");

    // render_wayland(data);
}




void
xdg_toplevel_configure( void *data,
                        struct xdg_toplevel *xdg_toplevel,
                        int32_t width,
                        int32_t height,
                        struct wl_array *states                     )
{
    if(callback_log_enabled) Print::ln("Callback: xdg_toplevel_configure");

    Wayland *wayland = (Wayland*)data;

    auto restrict_content_dims_fn = [wayland](i2 new_size_hint) -> i2
    {
        i2 restricted_size = new_size_hint;
        
        if(new_size_hint.x < 200)
            restricted_size.x = 200;
        if(new_size_hint.x > 2000)
            restricted_size.x = 2000;
        if(new_size_hint.y < 200)
            restricted_size.y = 200;
        if(new_size_hint.y > 1100)
            restricted_size.y = 1100;
        
        return restricted_size;
    };
    

    
    bool logging_enabled = false;

    // i2 content_pos = {  wayland->surfaces.decorations.border_width, 
    //                     wayland->surfaces.decorations.border_width + wayland->surfaces.decorations.topbar_height};

    i2 content_size_hint = {width, height};
    i2 content_size_hint_resitricted = restrict_content_dims_fn(content_size_hint);
    
    bool window_size_changed = content_size_hint != wayland->surfaces.get_content_dims();

    Print::ln({Str{"new_width = "}, Str::SI(width), Str{",  new_height = "}, Str::SI(height)});

    Vec<uint32_t> state_array {states->size, (uint32_t*)states->data};

    uint32_t* array_data = (uint32_t*)states->data;
    size_t number_of_values = states->size / 4;

    if(logging_enabled)
    {
        Print::buf("xdg_toplevel_configure called with ");
        Print::buf(Str::SI(number_of_values));
        Print::buf(" number of values.");
        Print::ln("");

    for(size_t i = 0; i < number_of_values ; i++)
    {
        Print::buf("Value ");
        Print::buf(Str::UI( i ));
        Print::buf(" = '");
        Print::buf(Str::SI( state_array[i] ));
        Print::buf("'  ");

        switch (state_array[i])
        {
        case 1:
            Print::ln("(maximized)");
            break;
        case 2:
            Print::ln("(fullscreen)");
            break;
        case 3:
            Print::ln("(resizing)");
            break;
        case 4:
            Print::ln("(activated)");
            break;
        
        default:
            Print::ln("(unknown)");
            break;
        }
    }

    }


    if(number_of_values == 0)
    {
        Print::ln("Window lost focus!");
    }
    if(number_of_values == 1)
    {
        if(window_size_changed && (state_array[0] == 4))
        {
            wayland->surfaces.window_size_change_detected = true;
            // wayland->surfaces.size_change_dims = restrict_window_dims_fn(new_window_size_hint);
            wayland->surfaces.size_change_dims = content_size_hint_resitricted;
            // wayland->surfaces.size_change_dims = {width , height};

            wayland->surfaces.decorations.maximized = false;
            wayland->surfaces.decorations.border_width = 15;
            // xdg_surface_set_window_geometry(wayland->xdg.surface, wayland->surfaces.decorations.border_width, wayland->surfaces.decorations.border_width, wayland->surfaces.get_content_dims().x, wayland->surfaces.get_content_dims().y);

            if(logging_enabled)
            {
            Print::buf("Resize detected while window being active (probably restored from maximized). New size = { ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.x));
            Print::buf(", ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.y));
            Print::ln(" }");
            }
        }


        bool window_focused_event = (state_array[0] == 1);
        if(window_focused_event)
        {
            wayland->surfaces.window_size_change_detected = true;
            // wayland->surfaces.size_change_dims = {width, height};
            wayland->surfaces.size_change_dims = content_size_hint_resitricted;

            if(logging_enabled)
            {
            Print::buf("window_focused_event. New size = { ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.x));
            Print::buf(", ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.y));
            Print::ln(" }");
            }
        }
    }
    else if(number_of_values == 2)
    {
        bool proper_resize_event = (state_array[0] == 3) && (state_array[1] == 4);
        if(proper_resize_event)
        {
            wayland->surfaces.window_size_change_detected = true;
            // wayland->surfaces.size_change_dims = {width, height};
            wayland->surfaces.size_change_dims = content_size_hint_resitricted;

            if(logging_enabled)
            {
            Print::buf("Wayland window size change detected. New size = { ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.x));
            Print::buf(", ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.y));
            Print::ln(" }");
            }
        }

        bool maximize_event = (state_array[0] == 1) && (state_array[1] == 4);
        if(maximize_event)
        {
            wayland->surfaces.window_size_change_detected = true;
            // wayland->surfaces.size_change_dims = {width, height};
            // wayland->surfaces.size_change_dims = content_size_hint_resitricted;
            wayland->surfaces.size_change_dims = {  content_size_hint_resitricted.x, 
                                                    content_size_hint_resitricted.y - wayland->surfaces.decorations.topbar_height};
            wayland->surfaces.decorations.maximized = true;
            wayland->surfaces.decorations.border_width = 0;
            // xdg_surface_set_window_geometry(wayland->xdg.surface, 0, 0, wayland->surfaces.get_content_dims().x, wayland->surfaces.get_content_dims().y);

            if(logging_enabled)
            {
            Print::buf("Wayland maximize event detected. New size = { ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.x));
            Print::buf(", ");
            Print::buf(Str::SI(wayland->surfaces.size_change_dims.y));
            Print::ln(" }");
            }
        }
    }

    
    
    // Print::ln(Str::SI( *(array_data + 0) ));
    // Print::ln(Str::SI( *(array_data + 1) ));
    // Print::ln(Str::SI( *(array_data + 2) ));
    // Print::ln(Str::SI( *((((int32_t)states->data))) ));

    // xdg_toplevel_state state = wl_array_for_each(0, states);
    // uint8_t *key;
    // wl_array_for_each(key, (uint8_t *)states)
    // {
    //     // Print::ln(Str::SI(*key));
    //     Print::ln("toplevel configure loop");
    // }
}

void
xdg_toplevel_close( void *data,
		            struct xdg_toplevel *xdg_toplevel)
{
    if(callback_log_enabled) Print::ln("Callback: xdg_toplevel_close");

    Wayland* wayland = (Wayland*) data;

    // Print::ln("xdg_toplevel_close called!");
    
    wayland->close();
}

void
xdg_toplevel_configure_bounds(  void *data,
                                struct xdg_toplevel *xdg_toplevel,
                                int32_t width,
                                int32_t height)
{
    if(callback_log_enabled) Print::ln("Callback: xdg_toplevel_configure_bounds");

    // Print::ln("xdg_toplevel_configure_bounds called!");
}

void
xdg_toplevel_wm_capabilities(   void *data,
                                struct xdg_toplevel *xdg_toplevel,
                                struct wl_array *capabilities)
{
    if(callback_log_enabled) Print::ln("Callback: xdg_toplevel_wm_capabilities");
    // Print::ln("xdg_toplevel_wm_capabilities called!");
}