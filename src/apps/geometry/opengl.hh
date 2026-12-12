#pragma once

#include <stdlib.h>

#include "lib/debug.hh"
#include "lib/io.hh"

#include "opengl/loader.hh"
#include "opengl/util.hh"
#include "opengl/program.hh"

#include "mesh.hh"

namespace OpenGL
{

typedef float Point3f[3];


struct VertexShader
{
    GLuint id = 0;
    Str program_name;

    void init(Str _program_name)
    {
        program_name = _program_name;
    
        Str shader_path_base = Str{"src/opengl/shaders/geometry/"} + program_name;
        Str vertex_shader_path = shader_path_base + Str{".vert"};
        Str vertex_shader_source = IO::cat(vertex_shader_path);
        const char* code_c_str = vertex_shader_source.to_c_str();

        id = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(id, 1, &code_c_str, NULL);
        glCompileShader(id);
        VertexShader::print_compile_result();
    }

    void print_compile_result()
    {
        GLint success = 0;
        glGetShaderiv(id, GL_COMPILE_STATUS, &success);

        if (!success) {
            GLint logLength = 0;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &logLength);

            if (logLength > 0) {
                char *log = (char*)malloc((size_t)logLength);
                glGetShaderInfoLog(id, logLength, NULL, log);
                fprintf(stderr, "Shader compile error:\n%s\n", log);
                free(log);
            }
        }
        else
        {
            Print::buf("Shader compiled successfully: ");
            Print::buf(program_name);
            Print::ln(".vert");
        }
    }

    void destroy()
    {
        glDeleteShader(id);
        id = 0;
    }
};

struct FragmentShader
{
    GLuint id = 0;
    Str program_name;

    void init(Str _program_name)
    {
        program_name = _program_name;
        Str shader_path_base = Str{"src/opengl/shaders/geometry/"} + program_name;
        Str fragment_shader_path = shader_path_base + Str{".frag"};
        Str fragment_shader_source = IO::cat(fragment_shader_path);
        const char* code_c_str = fragment_shader_source.to_c_str();

        id = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(id, 1, &code_c_str, NULL);
        glCompileShader(id);
        // return shader;

        print_compile_result();
    }


    void print_compile_result()
    {
        GLint success = 0;
        glGetShaderiv(id, GL_COMPILE_STATUS, &success);

        if (!success) {
            GLint logLength = 0;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &logLength);

            if (logLength > 0) {
                char *log = (char*)malloc((size_t)logLength);
                glGetShaderInfoLog(id, logLength, NULL, log);
                fprintf(stderr, "Shader compile error:\n%s\n", log);
                free(log);
            }
        }
        else
        {
            Print::buf("Shader compiled successfully: ");
            Print::buf(program_name);
            Print::ln(".frag");
        }
    }

    void destroy()
    {
        glDeleteShader(id);
        id = 0;
    }
};


struct Program
{
    GLuint id = 0;
    Str program_name;
    VertexShader vertex_shader;
    FragmentShader fragment_shader;

    Program& init(Str vertex_shader_source, Str fragment_shader_source)
    {
        id = glCreateProgram();

        vertex_shader.init(vertex_shader_source);
        fragment_shader.init(fragment_shader_source);

        glAttachShader(id, vertex_shader.id);
        glAttachShader(id, fragment_shader.id);
        glLinkProgram(id);

        return *this;
    }

    void check_linking_status()
    {
        GLint success;
        glGetProgramiv(id, GL_LINK_STATUS, &success);

        if (!success)
        {
            char log[4096];
            glGetProgramInfoLog(id, sizeof(log), nullptr, log);

            fprintf(stderr, "Shader linking failed:\n%s\n", log);
        }
        else
        {
            // glUseProgram(id);
            Print::buf("Shader program successfully linked. (");
            Print::buf(program_name);
            Print::buf(")\n");
        }
    }

    Program& init(Str _program_name)
    {
        program_name = _program_name;
        id = glCreateProgram();

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        // Str shader_path_base = Str{"src/opengl/shaders/geometry/"} + program_name;

        // Str vertex_shader_path = shader_path_base + Str{".vert"};
        // Str vertex_shader_source = IO::cat(vertex_shader_path);
        vertex_shader.init(program_name);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        // Str fragment_shader_path = shader_path_base + Str{".frag"};
        // Str fragment_shader_source = IO::cat(fragment_shader_path);
        fragment_shader.init(program_name);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        glAttachShader(id, vertex_shader.id);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        glAttachShader(id, fragment_shader.id);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        glLinkProgram(id);
        check_linking_status();
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
        glUseProgram(id);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        return *this;
    }
    
    void use()
    {
        glUseProgram(id);
        OpenGL::print_opengl_error(FILE_LINE_NUMBER);
    }

    void destroy()
    {
        glDeleteShader(fragment_shader.id);
        glDeleteShader(vertex_shader.id);
    }
};



struct Buffer
{
    enum Format {
        V3, // Three postion values
    } format;
    enum Type {
        Array,      // GL_ARRAY_BUFFER
        Element,    // GL_ELEMENT_ARRAY_BUFFER
    } type;

    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;

    uint element_count = 0;

    bool edited = false;


    Buffer* init(Mesh& mesh)
    {
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &ebo);

        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, mesh.verts.count_byte(), (const void*)mesh.verts.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.faces.count_byte(), (const void*)mesh.faces.data(), GL_STATIC_DRAW);
        element_count = mesh.faces.count() * 3;

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0* sizeof(float)));
        glEnableVertexAttribArray(0);
        
        // glBindVertexArray(0);

        OpenGL::print_opengl_error(FILE_LINE_NUMBER);

        return this;
    }


    void destroy()
    {
        glDeleteBuffers(1, &vbo);
    }
};


// template <typename T>
// struct Uniform
// {
//     T value;
//     const char* name = "";
//     GLint location = 0;

//     Uniform(const char* name) : name {name} {}

// };


template <typename T>
struct Uniform
{
    const char* name = "";
    GLint location = 0;

    Uniform(const char* name) : name {name} {}
};


} // 'OpenGL' END
