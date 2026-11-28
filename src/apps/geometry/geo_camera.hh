#pragma once

#include "lib/print.hh"

#include "math/vecmat.hh"
#include "math/const.hh"
#include "math/transform.hh"
#include "math/quarternion.hh"
#include "math/spherical.hh"

#include "projection.hh"




struct OrbitalContext
{

    // float rho   =  10.0f; // Radius
    // float theta =  0.0f; // x-y plane
    // float phi   =  PIHf; // z-axis

    float rho   =  10.0f; // Radius
    float theta =  0.0f; // x-y plane
    float phi   =  PIHf; // z-axis
    // float rho   =  3.0f; // Radius
    // float theta =  -PIHf; // x-y plane
    // float phi   =  0.0f; // z-axis

    float rho_min       = 0.3f;
    float rho_max       = 60.0f;
    float phi_min       = 0.01f;
    float phi_max       = 3.13f;

    void set_rho(float new_rho);
    void set_theta(float new_theta);
    void set_phi(float new_phi);

    float rho_clamp(float _rho);
    float phi_clamp(float _phi);

    void  rho_scale(float factor);
    void  theta_add(float delta);
    void  phi_add(float delta);
};


struct GeoCamera
{
    enum Type
    {
        OrbitCenter,
    } type = OrbitCenter;

    OrbitalContext orbital_context;

    m4f4 view;

    Projection projection;

    void init(int width, int height)
    {
        view = m4f4::I();
        
        projection.set_finite();
        projection.set_viewport(width, height);
    }


    m4f4 get_view_matrix()
    {
        m4f4 align_x_rot = m4f4::rotation_x(PIHf) * m4f4::rotation_z(-PIHf);

        // Translation
        f3 position = Spherical::to_cart(f3{orbital_context.rho, orbital_context.theta, orbital_context.phi});

        // Rotation
        float adjusted_phi = orbital_context.phi - PIHf;
        m4f4 phi_matrix = m4f4::rotation_y(-adjusted_phi);
        m4f4 theta_matrix = m4f4::rotation_z(orbital_context.theta);

        m4f4 translation_matrix = m4f4::translation(-position);
        m4f4 rotation_matrix = phi_matrix * theta_matrix;

        view = align_x_rot * rotation_matrix * translation_matrix;
        return view;
    }

};