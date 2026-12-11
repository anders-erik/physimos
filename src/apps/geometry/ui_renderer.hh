#pragma once

#include "ui/ui4/ui.hh"
#include "opengl.hh"


struct ProgramUI : public OpenGL::Program
{
    OpenGL::Uniform<f2> camera_pos {"camera_pos"};
    OpenGL::Uniform<f2> camera_size {"camera_size"};
    OpenGL::Uniform<m4f4> camera_mat {"camera_mat"};

    void cinit()
    {
        glUseProgram(id);

        camera_pos.location = glGetUniformLocation(id, camera_pos.name);
        camera_size.location = glGetUniformLocation(id, camera_size.name);
        camera_mat.location = glGetUniformLocation(id, camera_mat.name);
    }

    void set_camera_pos(f2 _camera_pos)
    {
        glUseProgram(id);
        glUniform2f(camera_pos.location, _camera_pos.x, _camera_pos.y);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
    }

    void set_camera_size(f2 _camera_size)
    {
        glUseProgram(id);
        glUniform2f(camera_size.location, _camera_size.x, _camera_size.y);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
    }

    void set_camera_mat(m4f4 _camera_mat)
    {
        glUseProgram(id);
        glUniformMatrix4fv(camera_mat.location, 1, GL_TRUE, _camera_mat.pointer_const());
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
    }
};


struct CameraUI
{
    f2 pos = {0.0f, 0.0f};
    f2 size = {1.0f, 1.0f};

    m4f4 get_matrix()
    {
        m4f4 matrix = m4f4();

        matrix.x.w = -pos.x;
        matrix.y.w = -pos.y;

        matrix.x.x = size.x;
        matrix.y.y = size.y;

        return matrix;
    }
};

struct RendererUI
{
    ProgramUI program;

    CameraUI camera_ui;

    // OpenGL::Buffer buffer;
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
    GLuint vbo_pos_size = 0;
    GLuint vbo_color = 0;
    uint element_count = 0;

    Arr<UIBox> ui_color_boxes;
    Arr<PX32> ui_color_colors;
    // Arr<UINodeVisibility> ui_node_visibilities;

    void init(UI& ui)
    {
        program.init("ui");
        program.cinit();


        // Mesh root_mesh = Mesh::create_unit_square();
        // mesh.create_unit_square();
        // root_mesh.scale_x(ui.root.box.size.x);
        // root_mesh.scale_y(ui.root.box.size.y);
        // Mesh root_mesh = Mesh::create_2D_box({ui.root.box.size.x, ui.root.box.size.y}, {ui.root.box.pos.x, ui.root.box.pos.y});
        // buffer.init(root_mesh);
        // Mesh root_mesh = Mesh::create_2D_box(ui.root.box.size, ui.root.box.pos);
        // Mesh unit_square_mesh = Mesh::create_unit_square();

        // Mesh mesh = Mesh::create_2D_box(ui.root.box.size, ui.root.box.pos);
        Mesh mesh = Mesh::create_unit_square();

        // Arr<UIBox> ui_boxes;
        // UIBox test_ui_box {{0.0f, 0.0f}, {300.0f, 300.0f}};
        // ui_boxes.push_back(test_ui_box);
        ui_color_boxes.push_back(ui.root.box);
        // ui.root.visibility.set_color(0xFFFFFFFF);
        ui.root.visibility.set_color(0x00000000);
        ui_color_colors.push_back(ui.root.visibility.value.color);

        ui_color_boxes.push_back(ui.root.children[0]->box);
        ui.root.children[0]->visibility.set_color(0xFF228800);
        ui_color_colors.push_back(ui.root.children[0]->visibility.value.color);


        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &vbo_pos_size);
        glGenBuffers(1, &vbo_color);
        glGenBuffers(1, &ebo);
        

        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, mesh.verts.count_byte(), (const void*)mesh.verts.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.faces.count_byte(), (const void*)mesh.faces.data(), GL_STATIC_DRAW);
        element_count = mesh.faces.count() * 3;

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0* sizeof(float)));
        glEnableVertexAttribArray(0);

        // BOX
        glBindBuffer(GL_ARRAY_BUFFER, vbo_pos_size);
        glBufferData(GL_ARRAY_BUFFER, ui_color_boxes.count_byte(), (const void*)ui_color_boxes.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(0* sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribDivisor(1, 1);


        // COLOR
        glBindBuffer(GL_ARRAY_BUFFER, vbo_color);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        glBufferData(GL_ARRAY_BUFFER, ui_color_colors.count_byte(), (const void*)ui_color_colors.data(), GL_STATIC_DRAW);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        // glVertexAttribPointer(2, 4,  GL_UNSIGNED_BYTE, GL_TRUE, sizeof(PX32), (void*)(0* sizeof(PX32)));
        // glVertexAttribPointer(2, 1,  GL_UNSIGNED_INT, GL_FALSE, sizeof(PX32), (void*)0);
        glVertexAttribIPointer(2, 1,  GL_UNSIGNED_INT, sizeof(PX32), (void*)0); // NECESSARY BECAUSE TARGET DATA TYPE IS INTEGRAL TYPE!
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        glEnableVertexAttribArray(2);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        glVertexAttribDivisor(2, 1);
        

        
        // glBindVertexArray(0);

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        camera_ui.pos.x = 0.0;
        camera_ui.pos.y = 0.0;
        // camera_ui.pos.x = -10.0;
        // camera_ui.pos.y = -10.0;
        // camera_ui.pos.x = -1.0;
        // camera_ui.pos.y = -1.0;
        // camera_ui.size.x = ui.root.box.size.x * 1.01;
        // camera_ui.size.y = ui.root.box.size.y * 1.01;
        // camera_ui.size.x = 0.001;
        // camera_ui.size.y = 0.001;
        // camera_ui.size.x = 4.0;
        // camera_ui.size.y = 4.0;
        camera_ui.size.x = ui.root.box.size.x * 1.0;
        camera_ui.size.y = ui.root.box.size.y * 1.0;

        program.set_camera_pos(camera_ui.pos);
        program.set_camera_size(camera_ui.size);
        program.set_camera_mat(camera_ui.get_matrix());
    }

    void draw()
    {
        program.use();

        // OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        // // glEnableVertexAttribArray(buffer.vao);
        glBindVertexArray(vao);
        // OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        // glPolygonMode (GL_FRONT_AND_BACK, GL_LINE);
        glPolygonMode (GL_FRONT_AND_BACK, GL_FILL);
        // OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        // glDrawElements( GL_TRIANGLES, buffer.element_count, GL_UNSIGNED_INT, (const void *)0);
        glDrawElementsInstanced( GL_TRIANGLES, element_count, GL_UNSIGNED_INT, (const void *)0, 2);
        // Print::ln(Str::UI(buffer.element_count));

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
    }

    void destroy()
    {
        program.destroy();
    }
};