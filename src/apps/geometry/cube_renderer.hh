#pragma once


#include "cube_program.hh"

struct RendererCube
{
    ProgramCube program_cube;    
    OpenGL::Buffer buffer_cube;

    MeshRender mesh_rend_context;

    float background_color = 0.0f;

    void init(int width, int height)
    {
        program_cube.init("cube");
        program_cube.cinit();
    }

    void set_mesh(Mesh mesh)
    {
        buffer_cube.init(mesh);
    }

    void draw(GeoCamera camera, float _time_s)
    {
        program_cube.use();

        // BACKGROUND
        background_color = 0.5f * sin(_time_s);
        glClearColor(background_color, background_color, background_color, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // CUBE
        program_cube.use();
        program_cube.set_view_matrix(camera.get_view_matrix());
        program_cube.set_projection_matrix(camera.projection.matrix());

        glEnableVertexAttribArray(buffer_cube.vao);
        OpenGL::print_opengl_error();

        glPolygonMode (GL_FRONT_AND_BACK, GL_LINE);
        // glPolygonMode (GL_FRONT_AND_BACK, GL_FILL);

        // glDrawArrays(GL_TRIANGLES, 0, 6);
        // glDrawArrays(GL_LINES, 0, 6);
        // glDrawElements(GL_TRIANGLES, 2, GL_UNSIGNED_INT, (const void *)0);
        // glDrawElements( GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void *)0);
        // glDrawElements( GL_TRIANGLES, 12, GL_UNSIGNED_INT, (const void *)0);
        glDrawElements( GL_TRIANGLES, 36, GL_UNSIGNED_INT, (const void *)0);

        OpenGL::print_opengl_error();
    }

    void destroy()
    {
        program_cube.destroy();
        buffer_cube.destroy();
    }
};


