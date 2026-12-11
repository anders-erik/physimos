#version 330 core

struct UIContext
{
    vec2 pos;
    vec2 size;
    int color;
};

layout(location = 0) in vec3 pos_a;
layout(location = 1) in vec4 pos_size_i;
// layout(location = 1) in UIContext context;
layout(location = 2) in uint color_a;

flat out uint color_in;

uniform vec2 camera_pos;
uniform vec2 camera_size;
uniform mat4 camera_mat; // NOT CURRRENTLY BEING USED

uniform UIContext contexts[100];

vec3 position_transform(vec3 vert_pos, vec2 cam_pos, vec2 cam_size)
{
    vec3 pos = vert_pos;
    pos -= vec3(cam_pos, 1.0);
    pos /= vec3(cam_size / 2, 1.0);
    pos -= vec3(1.0, 1.0, 0.0);
    return pos;
}


void main()
{
    vec2 pos_i = vec2(pos_size_i.x, pos_size_i.y);
    vec2 size_i = vec2(pos_size_i.z, pos_size_i.w);
    // vec2 pos_i = vec2(pos_size_i.z, pos_size_i.w);
    // vec2 pos_i = vec2(200, 200);

    // 
    vec3 pos_scale = pos_a;
    pos_scale.x *= size_i.x;
    pos_scale.y *= size_i.y;

    vec3 pos_box_shift = pos_scale;
    pos_box_shift.x += pos_i.x;
    pos_box_shift.y += pos_i.y;

    // vec3 pos = position_transform(pos_a, camera_pos, camera_size);
    vec3 pos = position_transform(pos_box_shift, camera_pos, camera_size);


    UIContext context = contexts[gl_InstanceID];

    // int index = gl_InstanceID;

    // vec2 camera_pos_with_offset = vec2(camera_pos[0], camera_pos[1]);
    // // mat4 view =
    mat4 I = mat4(  1.0, 0.0, 0.0, 0.0, 
                    0.0, 1.0, 0.0, 0.0, 
                    0.0, 0.0, 1.0, 0.0, 
                    0.0, 0.0, 0.0, 1.0  );


    mat4 shift = I;
    mat4 scale = I;

    shift[3][0] = (pos_a.x-camera_pos.x) - 1;
    shift[3][1] = (pos_a.y-camera_pos.y) - 1;

    scale[0][0] = 1 / camera_size.x;
    scale[1][1] = 1 / camera_size.y;

    // mat4 camera_view_matrix = shift * scale;

    // aMat4[3][0] = camera_pos.x;
    // aMat4[2][0] = camera_pos.y;
    // aMat4[3][0] = camera_pos[1];

    // vec3 pos = pos_a;
    // pos.x = pos.x - camera_pos.x;
    // pos.x = 0.01;


    color_in = color_a;

    // vec4 pos = vec4(pos_a, 1.0);
    // gl_Position = view * pos;
    // gl_Position = camera_pos_with_offset;
    // gl_Position = I * vec4(pos_a, 1.0);
    // gl_Position = camera_mat * vec4(pos_a, 1.0);
    // gl_Position = camera_view_matrix * vec4(pos_a, 1.0);
    gl_Position = vec4(pos, 1.0);

}