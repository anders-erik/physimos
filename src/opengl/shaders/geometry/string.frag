
#version 330 core

// uniform float color;

// flat in uint color_in;

uniform sampler2D texture1;

out vec4 FragColor;

in float vert_id;
in float instance_id;
// in float ascii_offset;

in vec2 tex_uv;

void main()
{

    // float char_height = 23.0;
    // float char_offset_y = ascii_offset * 0.01;

    float VERT_COLOR_ID = vert_id / 10.0;

    // float y_min = 0.60;
    // float y_max = 0.64;
    float y_min = 0.0;
    float y_max = 1.0;

    vec2 TexCoord = vec2(0.0, 0.0);
    // TexCoord = vec2(0.25, 0.25);
    // TexCoord = vec2(0.25, 0.75);
    // TexCoord = vec2(0.75, 0.25);
    // TexCoord = vec2(0.75, 0.75);
    // if(vert_id == float(0))
    //     TexCoord = vec2(0.25, 0.25);
    // if(vert_id == float(1))
    //     TexCoord = vec2(0.25, 0.75);

    if(vert_id == 0.0)
        TexCoord = vec2(0.0, y_min);
    if(vert_id == 1.0)
        TexCoord = vec2(1.0, y_min);
    if(vert_id == 2.0)
        TexCoord = vec2(1.0, y_max);
    if(vert_id == 3.0)
        TexCoord = vec2(0.0, y_max);



    
    if(vert_id == 0.0)
        VERT_COLOR_ID = 0.1;
    if(vert_id == 1.0)
        VERT_COLOR_ID = 0.2;
    if(vert_id == 2.0)
        VERT_COLOR_ID = 0.3;
    if(vert_id == 3.0)
        VERT_COLOR_ID = 0.4;
    if(vert_id == 4.0)
        VERT_COLOR_ID = 0.5;
    if(vert_id == 5.0)
        VERT_COLOR_ID = 0.6;

    // float color_component = color;

    // FragColor = vec4(color_component, color_component, color_component, 1.0);
    // FragColor = vec4(0.0, 0.0, 0.0, 1.0);
    // FragColor = vec4(0.0, 0.0, 0.0, 0.6);
    // FragColor = vec4(1.0, 0.1, 0.6, 1.0); // pink

    FragColor = texture(texture1, tex_uv);
    // FragColor = texture(texture1, TexCoord);
    // FragColor = vec4( VERT_COLOR_ID, VERT_COLOR_ID, VERT_COLOR_ID, 1.0);
    
    
    // FragColor = color;
}