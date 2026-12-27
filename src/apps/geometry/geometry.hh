
#pragma once

#include <cassert>

#include "lib/assert.hh"
#include "lib/io.hh"

#include "ui/ui4/ui.hh"

#include "geo_camera.hh"
#include "mesh.hh"

#include "ui_renderer.hh"
#include "cube_renderer.hh"
#include "string_renderer.hh"




struct Geometry
{
    Mesh mesh;
    GeoCamera camera;
    i32 render_counter = 0;

    UI ui;

    RendererCube renderer_cube;
    RendererUI renderer_ui;

    void init(int width, int height)
    {
        camera.init(width, height);
        mesh = Mesh::create_cube();
        // mesh.scale_x(0.1f);

        ui.root.box = {{0, 0}, {width, height}};

        UINode* new_node = ui.new_node(&ui.root);
        new_node->box = {{100, 100}, {20, 20}};
        new_node->set_label("label!");

        renderer_ui.init(ui);

        renderer_cube.init(width, height);
        renderer_cube.set_mesh(mesh);
    }

    void draw(float _time_s, i2 viewport_size)
    {
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBlendFunc(GL_DST_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable( GL_BLEND );

        renderer_cube.draw(camera, _time_s);
        renderer_ui.draw();

        Arr<StringRendererData> string_render_datas;

        auto uinode_to_renderdata = [](UINode* node) -> StringRendererData
        {
            return {
                node->data_manager.get_label().str, 
                node->box.pos, 
                0.0f
            };
        };

        StringRendererData string_renderer_data = uinode_to_renderdata(ui.root.children[0]);

        // uinode_to_renderdata(ui.root)
        // StringRendererData StringRendererData {"Hello there!", {10, 10}, 0.0f};
        // StringRendererData StringRendererData {
        //     ui.root.children[0]->data_manager.get_label().str, 
        //     ui.root.children[0]->box.pos, 
        //     0.0f
        // };
        string_render_datas.push_back(string_renderer_data);

        render_strings(string_render_datas, viewport_size);
        render_counter++;
    }

    void destroy()
    {
        renderer_cube.destroy();
        renderer_ui.destroy();
    }
};
