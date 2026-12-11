
#version 330 core

uniform float color;

flat in uint color_in;

out vec4 FragColor;



vec4 unpackRGBA(uint color_uint)
{
    return vec4(
        (color_uint >> 24u) & 0xFFu,
        (color_uint >> 16u) & 0xFFu,
        (color_uint >>  8u) & 0xFFu,
         color_uint         & 0xFFu
    ) / 255.0;
    // float A = (color_uint & 0xFFu) / 255.0;
    // return vec4(1.0, 0.0, 0.0, A);
}

vec4 uint_color_to_vec4(uint color_uint)
{
    vec4 color_vec4 = vec4(0.0, 0.0, 0.0, 0.5);

    uint color_uint_R =  color_uint >> 24;
    // float color_float_R =  (float) color_uint_R;
    float color_float_R =  float(color_uint_R);
    color_vec4.x = color_float_R / 255.0;
    // color_vec4.x = .05;

    return color_vec4;
}

void main()
{
    float color_component = color;

    // FragColor = vec4(color_component, color_component, color_component, 1.0);
    // FragColor = vec4(0.0, 0.0, 0.0, 1.0);
    // FragColor = vec4(0.0, 0.0, 0.0, 0.6);
    // FragColor = vec4(1.0, 0.1, 0.6, 1.0); // pink
    // FragColor = vec4(color_in.x, 0.0, 0.0, 0.6);

    // FragColor = uint_color_to_vec4(color_in);
    FragColor = unpackRGBA(color_in);
    // FragColor = color_in;
}