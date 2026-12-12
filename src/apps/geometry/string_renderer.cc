

#include "lib/print.hh"

#include "opengl.hh"

#include "string_renderer.hh"

#include "phont/font1.hh"
#include "io/bmp2/BMP.hh"
#include "ui/ui4/ui_box.hh"

struct ProgramString : public OpenGL::Program
{
    OpenGL::Uniform<f2> camera_pos {"camera_pos"};
    OpenGL::Uniform<f2> camera_size {"camera_size"};

    void cinit()
    {
        glUseProgram(id);

        camera_pos.location = glGetUniformLocation(id, camera_pos.name);
        camera_size.location = glGetUniformLocation(id, camera_size.name);

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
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

};

ProgramString program_string;
GLuint vao = 0;
GLuint vbo = 0;
GLuint ebo = 0;
GLuint vbo_pos_size = 0;
GLuint vbo_string = 0;
const uint STRING_SIZE_VRAM = 100;
unsigned int texture_id = 0;
Mesh mesh;

float font_height = 23.0f;
float font_width = 12.0f;
static bool initialized = false;

static void init()
{
    program_string.use();

    Bitmap& font_1 = Font1::get_12x2300_RGBA();
    // Bitmap font_1 = Font1::get_char_12x23_RGBA('a');
    Bitmap font_1_green = font_1;
    // font_1_green.set_format(PX32F::RGBA);
    // font_1.flip_endianness();
    font_1_green.clear_RGBA(0x0000FFFF);

    Bitmap bitmap_test {2, 2};
    // Print::ln(Str::UI(bitmap_test.w()));
    // Print::ln(Str::UI(bitmap_test.h()));
    bitmap_test.set_format(PX32F::RGBA);
    bitmap_test[0, 0] = 0xFF2288FF;
    bitmap_test[1, 0] = 0x333333FF;
    bitmap_test[0, 1] = 0x888888FF;
    bitmap_test[1, 1] = 0xAAAAAAFF;
    // bitmap_test.clear_RGBA(0x00FF00FF);
    // bitmap_test.flip_endianness();
    BMPIO::SExport_PX32RGBA("tmp/aaaaaaaa.bmp", bitmap_test);
    bitmap_test.flip_endianness();

    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id); 
     // set the texture wrapping parameters
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // glGenerateMipmap(GL_TEXTURE_2D);
    
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, icon_width, icon_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels_data_raw);
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, font_1.w(), font_1.h(), 0, GL_RGBA, GL_UNSIGNED_BYTE, (const void*)font_1_green.get_data_mut());
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, font_1.w(), font_1.h(), 0, GL_RGBA, GL_UNSIGNED_BYTE, (const void*)font_1.get_data_mut());
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, bitmap_test.w(), bitmap_test.h(), 0, GL_RGBA, GL_UNSIGNED_BYTE, (const void*)bitmap_test.get_data_mut());
    // glGenerateMipmap(GL_TEXTURE_2D);
    
    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, texture_id);

    struct VertTex
    {
        f3 verts;
        f2 uv;
    };
    Arr<VertTex> mesh_verts;
    mesh_verts.push_back({{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}});
    mesh_verts.push_back({{1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}});
    mesh_verts.push_back({{1.0f, 1.0f, 0.0f}, {1.0f, 1.0f}});
    mesh_verts.push_back({{0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}});
    // const mesh_verts float[4]
    mesh = Mesh::create_unit_square();

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &vbo_pos_size);
    glGenBuffers(1, &ebo);
    

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, mesh.verts.count_byte(), (const void*)mesh.verts.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.faces.count_byte(), (const void*)mesh.faces.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0* sizeof(float)));
    glEnableVertexAttribArray(0);

    
    

    // BOX
    UIBox ui_box = {{0.0f, 0.0f}, {12.0f, 23.0f}};
    Arr<UIBox> ui_boxes;
    ui_boxes.set(ui_box, STRING_SIZE_VRAM);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_pos_size);
    glBufferData(GL_ARRAY_BUFFER, ui_boxes.count_byte(), (const void*)ui_boxes.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(0* sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1);

    
    // STRING
    Str str = "stringsss";
    str.allocate(10);   
    glGenBuffers(1, &vbo_string);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_string);
    glBufferData(GL_ARRAY_BUFFER, STRING_SIZE_VRAM, (const void*)str.data(), GL_STATIC_DRAW);
    
    glVertexAttribIPointer(2, 1, GL_BYTE, sizeof(char), (void*)0);
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);

    // glBindVertexArray(0);
}

void render_strings(Arr<StringRendererData>& string_render_datas, f2 viewport_size)
{
    // Print::ln("Hello, from string renderer!");

    if(!initialized)
    {
        program_string.init("string");
        program_string.cinit();
        init();
        initialized = true;
    }

    // program_string.set_camera_size(viewport_size);
    
    // Bitmap a_bmp = Font1::get_char_12x23_RGBA('a');
    // a_bmp.flip_endianness();
    // Bitmap a_bmp = Font1::get_char('a');
    // a_bmp.set_format(PX32F::ARGB);
    // a_bmp.set_format(PX32F::RGBA);

    // BMPIO::SExport_PX32RGBA("tmp/aaa.bmp", a_bmp);


    program_string.use();
    
    program_string.set_camera_pos({0, 0});
    program_string.set_camera_size(viewport_size);

    glBindVertexArray(vao);

    Str string = string_render_datas[0].str;
    // Str str = "string";
    // str.allocate(10);
    // glGenBuffers(1, &vbo_string);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_string);
    glBufferData(GL_ARRAY_BUFFER, string.size(), (const void*)string.data(), GL_STATIC_DRAW);
    glVertexAttribIPointer(2, 1, GL_BYTE, sizeof(char), (void*)0);
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);

    // UIBox ui_box = {{10.0f, 10.0f}, {font_width * string_render_datas[0].str.size(), font_height}};
    // glBindBuffer(GL_ARRAY_BUFFER, vbo_pos_size);
    // glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(UIBox), (const void*)&ui_box);

    glBindVertexArray(vao);
    // OpenGL::print_opengl_error(FILE_LINE_NUMBER);

    // glPolygonMode (GL_FRONT_AND_BACK, GL_LINE);
    glPolygonMode (GL_FRONT_AND_BACK, GL_FILL);
    // OpenGL::print_opengl_error(FILE_LINE_NUMBER);

    // glDrawElements( GL_TRIANGLES, buffer.element_count, GL_UNSIGNED_INT, (const void *)0);
    glDrawElementsInstanced( GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void *)0, string.size());
    // Print::ln(Str::UI(buffer.element_count));

    OpenGL::print_opengl_error(FILE_LINE_NUMBER);
}