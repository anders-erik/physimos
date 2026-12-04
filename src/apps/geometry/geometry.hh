
#pragma once

#include <cassert>

#include "lib/assert.hh"
#include "lib/io.hh"

#include "geo_camera.hh"
#include "mesh.hh"

#include "ui_renderer.hh"
#include "cube_renderer.hh"



struct Geometry
{
    Mesh mesh;
    GeoCamera camera;
    i32 render_counter = 0;

    RendererCube renderer;

    void init(int width, int height)
    {
        camera.init(width, height);
        mesh = Mesh::create_cube();

        renderer.init(width, height);
        renderer.set_mesh(mesh);
    }

    void draw(float _time_s)
    {
        renderer.draw(camera, _time_s);
        render_counter++;
    }

    void destroy()
    {
        renderer.destroy();
    }
};
