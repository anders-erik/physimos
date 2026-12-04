#version 330 core

layout(location = 0) in vec3 aPos;
// layout(location = 1) in float aColor;

uniform vec2 camera_pos;
uniform vec2 camera_size;

uniform mat4 camera_mat;

void main()
{
    // vec2 camera_pos_with_offset = vec2(camera_pos[0], camera_pos[1]);
    // // mat4 view =
    mat4 I = mat4(  1.0, 0.0, 0.0, 0.0, 
                    0.0, 1.0, 0.0, 0.0, 
                    0.0, 0.0, 1.0, 0.0, 
                    0.0, 0.0, 0.0, 1.0  );
                

    mat4 shift = I;
    mat4 scale = I;

    shift[3][0] = (aPos.x-camera_pos.x) - 1;
    shift[3][1] = (aPos.y-camera_pos.y) - 1;

    scale[0][0] = 1 / camera_size.x;
    scale[1][1] = 1 / camera_size.y;

    mat4 camera_view_matrix = shift * scale;

    // aMat4[3][0] = camera_pos.x;
    // aMat4[2][0] = camera_pos.y;
    // aMat4[3][0] = camera_pos[1];

    // vec3 pos = aPos;
    // pos.x = pos.x - camera_pos.x;
    // pos.x = 0.01;


    // vec4 pos = vec4(aPos, 1.0);
    // gl_Position = view * pos;
    // gl_Position = camera_pos_with_offset;
    // gl_Position = I * vec4(aPos, 1.0);
    // gl_Position = camera_mat * vec4(aPos, 1.0);
    gl_Position = camera_view_matrix * vec4(aPos, 1.0);
}