#pragma once

#include "lib/arr.hh"
#include "math/vecmat.hh"


/* Mesh rendering context */
struct MeshRender
{
    float color = 0.4f;
    bool wireframe = false;
};



struct Mesh
{
    Arr<f3> verts;
    Arr<i3> faces;
    Arr<i2> edges;

    void scale_x(float _scale)
    {
        for(uint i = 0; i < verts.count(); i++)
        {
            verts[i].x = verts[i].x * _scale;
        }
    }
    void scale_y(float _scale)
    {
        for(uint i = 0; i < verts.count(); i++)
        {
            verts[i].y = verts[i].y * _scale;
        }
    }

    void shift_x(float dx)
    {
        for(uint i = 0; i < verts.count(); i++)
        {
            verts[i].x = verts[i].x + dx;
        }
    }
    void shift_y(float dy)
    {
        for(uint i = 0; i < verts.count(); i++)
        {
            verts[i].y = verts[i].y + dy;
        }
    }

    static Mesh create_rectangle()
    {
        Mesh mesh;

        mesh.verts.set({}, 4);
        mesh.verts[0] = {-1.0f, -2.0f, 0.0f};
        mesh.verts[1] = {-1.0f,  2.0f, 0.0f};
        mesh.verts[2] = { 1.0f,  2.0f, 0.0f};
        mesh.verts[3] = { 1.0f, -2.0f, 0.0f};

        mesh.faces.set({}, 2);
        mesh.faces[0] = {0, 1, 2};
        mesh.faces[1] = {2, 3, 0};

        mesh.edges.set({}, 5);
        mesh.edges[0] = {0, 1};
        mesh.edges[1] = {1, 2};
        mesh.edges[2] = {2, 3};
        mesh.edges[3] = {3, 0};
        mesh.edges[4] = {1, 3};

        return mesh;
    }

    static Mesh create_unit_square()
    {
        Mesh mesh;

        mesh.verts.set({}, 4);
        mesh.verts[0] = {0.0f, 0.0f, 0.0f};
        mesh.verts[1] = {1.0f, 0.0f, 0.0f};
        mesh.verts[2] = {1.0f, 1.0f, 0.0f};
        mesh.verts[3] = {0.0f, 1.0f, 0.0f};

        mesh.faces.set({}, 2);
        mesh.faces[0] = {0, 1, 2};
        mesh.faces[1] = {0, 2, 3};

        mesh.edges.set({}, 4);
        mesh.edges[0] = {0, 1};
        mesh.edges[1] = {1, 2};
        mesh.edges[2] = {2, 3};
        mesh.edges[3] = {3, 0};

        return mesh;
    }

    static Mesh create_2D_box(f2 size, f2 pos)
    {
        Mesh mesh = create_unit_square();

        mesh.scale_x(size.x);
        mesh.scale_y(size.y);
        mesh.shift_x(pos.x);
        mesh.shift_y(pos.y);

        return mesh;
    }

    static Mesh create_cube()
    {
        Mesh mesh;

        mesh.verts.set({}, 8);
        // negative z
        mesh.verts[0] = { 1.0f,  1.0f, -1.0f};
        mesh.verts[1] = {-1.0f,  1.0f, -1.0f};
        mesh.verts[2] = {-1.0f, -1.0f, -1.0f};
        mesh.verts[3] = { 1.0f, -1.0f, -1.0f};
        // positive z
        mesh.verts[4] = { 1.0f,  1.0f,  1.0f};
        mesh.verts[5] = {-1.0f,  1.0f,  1.0f};
        mesh.verts[6] = {-1.0f, -1.0f,  1.0f};
        mesh.verts[7] = { 1.0f, -1.0f,  1.0f};

        mesh.faces.set({}, 12);
        // z-negative
        mesh.faces[0]  =    {0, 1, 2};
        mesh.faces[1]  =    {2, 3, 0};
        // z-positive
        mesh.faces[2]  =    {4, 5, 6};
        mesh.faces[3]  =    {6, 7, 4};
        // x positive
        mesh.faces[4]  =    {0, 3, 7};
        mesh.faces[5]  =    {0, 7, 4};
        // y positive
        mesh.faces[6]  =    {1, 0, 4};
        mesh.faces[7]  =    {1, 4, 5};
        // x negative
        mesh.faces[8]  =    {2, 1, 5};
        mesh.faces[9]  =    {2, 5, 6};
        // y negative
        mesh.faces[10] =    {3, 2, 6};
        mesh.faces[11] =    {3, 6, 7};


        mesh.edges.set({}, 12);
        // z negative
        mesh.edges[0]   = {0, 1};
        mesh.edges[1]   = {1, 2};
        mesh.edges[2]   = {2, 3};
        mesh.edges[3]   = {3, 0};
        // z positive
        mesh.edges[4]   = {4, 5};
        mesh.edges[5]   = {5, 6};
        mesh.edges[6]   = {6, 7};
        mesh.edges[7]   = {7, 4};
        // z plane connections
        mesh.edges[8]   = {0, 4};
        mesh.edges[9]   = {1, 5};
        mesh.edges[11]  = {2, 6};
        mesh.edges[10]  = {3, 7};

        return mesh;
    }
};

typedef Arr<Mesh> Meshes;
