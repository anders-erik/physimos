#pragma once

#include "lib/debug.hh"
#include "opengl.hh"

struct ProgramCube : public OpenGL::Program
{
    OpenGL::Uniform<float> color {"color"};
    OpenGL::Uniform<float> time_s {"time_s"};
    OpenGL::Uniform<m4f4> view_matrix {"view"};
    OpenGL::Uniform<m4f4> projection_matrix {"projection"};

    void cinit()
    {
        glUseProgram(id);

        color.location = glGetUniformLocation(id, color.name);
        glUniform1f(color.location, 0.4f); // Must have a bound program to prevent error!

        time_s.location = glGetUniformLocation(id, time_s.name);
        // glUniform1f(time_s.location, time_s.value);
        set_time_s(0.0f);

        // view_matrix.value = m4f4::scale(1.0f);
        view_matrix.location = glGetUniformLocation(id, view_matrix.name);
        set_view_matrix(m4f4{});
        // glUniformMatrix4fv(view_matrix.location, 1, GL_FALSE, view_matrix.value.pointer_const());

        // projection_matrix.value = m4f4::scale(1.0f);
        projection_matrix.location = glGetUniformLocation(id, projection_matrix.name);
        set_projection_matrix(m4f4{});
        // glUniformMatrix4fv(projection_matrix.location, 1, GL_FALSE, projection_matrix.value.pointer_const());

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
    }

    void set_color(float _color)
    {
        glUseProgram(id);
        glUniform1f(color.location, _color);
    }

    void set_time_s(float _time_s)
    {
        glUseProgram(id);
        glUniform1f(time_s.location, _time_s);
    }

    void set_view_matrix(m4f4 _view_matrix)
    {
        glUseProgram(id);
        // glUniform1f(time_s.location, (float*) &_view_matrix);
        glUniformMatrix4fv(view_matrix.location, 1, GL_TRUE, _view_matrix.pointer_const());
        // glUniformMatrix4fv(view_matrix.location, 1, GL_FALSE, _view_matrix.pointer_const());
    }

    void set_projection_matrix(m4f4 _projection_matrix)
    {
        glUseProgram(id);
        // glUniform1f(time_s.location, (float*) &_projection_matrix);
        glUniformMatrix4fv(projection_matrix.location, 1, GL_TRUE, _projection_matrix.pointer_const());
        // glUniformMatrix4fv(view_matrix.location, 1, GL_FALSE, _projection_matrix.pointer_const());
    }
};


