#include <cmath>

#include "lib/print.hh"
#include "lib/clock.hh"

#include "rend/sw/swrend.hh"


#include "window/wayland1/wayland.hh"
#include "window/wayland1/wl-defs.hh"
#include "window/wayland1/wl-callbacks.hh"

#include "ui/ui4/ui.hh"

#include "geo_camera.hh"
#include "opengl.hh"
#include "geometry.hh"

Stopwatch stopwatch;



int main()
{
    Print::ln("Hello, from Geometry! \n");

    Clock clock;
    PerformanceClock performance_clock;
    int render_count = 0;

    Wayland wayland;
    wayland.init({  .width = 800, 
                    .height = 600, 
                    // .rendering_type = WaylandRenderingType::SWR,
                    .rendering_type = WaylandRenderingType::OpenGL, 
                    .window_title = "Main Geometry"                 });

    struct wl_callback *cb;

    SWR::Renderer swrenderer;
    Geometry geometry;
    RendererUI renderer_ui;


    UI4::Root ui4root;

    i2 i2_size = UI4::Size::get(1234.0f);
    Print::buf(Str::SI(i2_size.x));
    Print::buf(", ");
    Print::buf(Str::SI(i2_size.y));
    Print::buf("\n");


    i2_size = UI4::Size::get(1234);
    Print::buf(Str::SI(i2_size.x));
    Print::buf(", ");
    Print::buf(Str::SI(i2_size.y));
    Print::buf("\n");



    if(wayland.surfaces.render_type == WaylandRenderingType::SWR)
    {
        swrenderer.set_buffer( wayland.get_content_buffer() );
        swrenderer.clear(0xFF555555);
    }
    else if(wayland.surfaces.render_type == WaylandRenderingType::OpenGL)
    {
        cb = wl_surface_frame(wayland.surfaces.opengl.wl_surface);
        wl_callback_add_listener(cb, &wayland.surfaces.opengl.callback_listener, &wayland);

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        // OpenGL::set_viewport_size(wayland.surfaces.opengl.egl.width, wayland.surfaces.opengl.egl.height);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        
        geometry.init(wayland.get_size().x, wayland.get_size().y);
        geometry.draw(clock.get_start_epoch_s(), wayland.get_size());
        // cube.init();
        // cube.draw();
    }

    // HID::ModKeys mod_keys;
    // mod_keys.press(HID::ModKeys::Ctrl);
    // mod_keys.print();
    // mod_keys.press(HID::ModKeys::Alt);
    // mod_keys.print();
    // mod_keys.release(HID::ModKeys::Ctrl);
    // mod_keys.release(HID::ModKeys::Alt);
    // mod_keys.print();

    HID::ModifyerKey mod_key;
    HID::Input user_input;

    float current_time_s = 0.0f;
    float previous_time_s = 0.0f;
    float delta_time_s = 0.0f;

    while(wayland.frame_step())
    {
        if(wayland.set_size())
        {
            int new_width = wayland.get_size().x;
            int new_height = wayland.get_size().y;

            if(wayland.surfaces.render_type == WaylandRenderingType::SWR)
            {

            }
            if(wayland.surfaces.render_type == WaylandRenderingType::OpenGL)
            {
                OpenGL::set_viewport_size(new_width, new_height);
            }

            geometry.camera.projection.set_viewport(new_width, new_height);
        }

        // = geometry.time_s
        previous_time_s = current_time_s;
        current_time_s  = clock.get_start_epoch_s();
        delta_time_s = current_time_s - previous_time_s;

        // Print::buf("current_s = ");
        // Print::ln(Str::FL(current_s, 3, Str::FloatRep::Fixed));

        // Print::buf("delta_time_s = ");
        // Print::ln(Str::FL(delta_time_s, 3, Str::FloatRep::Fixed));

        // geometry.time_s += current_s;
        // geometry.set_time_s(current_s * 100.0f);

        // geometry.color += 0.001f;

        

        // geometry.camera.rotate(f3::Z(), 0.01f);

        Arr<HID::Input> user_inputs = wayland.get_new_input_events();
        for(uint i = 0; i < user_inputs.count(); i++)
        {
            HID::Input user_input = user_inputs[i];

            // user_input.key_modifiers.print();

            if(user_input.is_scroll_input())
            {

                // opengl_triangle.color += 0.1f;
                // opengl_triangle.view_matrix.value.print();
                if(user_input.data.scroll_input.scroll_direction == HID::ScrollDirection::Up)
                {
                    geometry.camera.orbital_context.rho_scale(0.8f);
                    // f3 forward = geometry.camera.get_forward();
                    // geometry.camera.move( forward );
                    // geometry.camera.move(f3::X() * 0.1f);
                    // opengl_triangle.view_matrix.value * 0.9f;
                }
                if(user_input.data.scroll_input.scroll_direction == HID::ScrollDirection::Down)
                {
                    // geometry.camera.move( -geometry.camera.get_forward() );
                    geometry.camera.orbital_context.rho_scale(1.2);
                    // geometry.camera.move(f3::X() * -0.1f);
                    // opengl_triangle.view_matrix.value * 1.1f;
                }

                // opengl_triangle.view_matrix.value.w.w = 1.0f;
                // Print::ln("Scroll");
                // opengl_triangle.view_matrix.value.print();
            }
            if(user_input.is_mouse_move())
            {
                if(user_input.mouse_button_state.tertiary_down)
                {
                    d2 move_delta = user_input.data.move.delta();
                    if(move_delta.x > 0.0f)
                        geometry.camera.orbital_context.theta_add(0.01f);
                    else if(move_delta.x < 0.0f)
                        geometry.camera.orbital_context.theta_add(-0.01f);
                    if(move_delta.y > 0.0f)
                        geometry.camera.orbital_context.phi_add(-0.01f);
                        // geometry.camera.adjusted_phi += 0.01f;
                    else if(move_delta.y < 0.0f)
                        geometry.camera.orbital_context.phi_add(0.01f);
                    
                }
            }
            if(user_input.is_key_input())
            {
                HID::Keys key = user_input.data.key_input.key;
                if(user_input.data.key_input.action == HID::KeyButtonAction::Press)
                {
                    // Print::buf(user_input.event_data.key_input.to_str());

                    

                    // if(key == Keys::W)
                    //     geometry.camera.move(-f3::Z());
                    // if(key == Keys::S)
                    //     geometry.camera.move(f3::Z());
                    // if(key == Keys::A)
                    //     geometry.camera.move(-f3::X());
                    // if(key == Keys::D)
                    //     geometry.camera.move(f3::X());
                    // if(key == Keys::Q)
                    //     geometry.camera.move(-f3::Y());
                    // if(key == Keys::E)
                    //     geometry.camera.move(f3::Y());
                }
            }
        }
        user_inputs.clear();

        

        if(wayland.surfaces.render_type == WaylandRenderingType::SWR)
        {
            swrenderer.set_buffer( wayland.get_content_buffer() );
            swrenderer.clear(0xFF654321);
        }
        else if(wayland.surfaces.render_type == WaylandRenderingType::OpenGL)
        {
            geometry.renderer_cube.program_cube.set_time_s(current_time_s);
            geometry.draw(clock.get_start_epoch_s(), wayland.get_size());
            wayland.surfaces.opengl.egl.swap_buffers();
        }

        // usleep(10000);
        usleep(1000);

        render_count++;
        Print::buf("render_count = ");
        Print::ln(Str::SI(render_count));
        // prev_time = clock.get_unix_epoch_ms();
        // clock.print_current_m_sec();
        // performance_clock.fps_step(true);
        // Print::ln("");
    }

    return 0;
}
