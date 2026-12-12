#version 330 core



layout(location = 0) in vec3 pos_a;
layout(location = 1) in vec4 pos_size_i;
// layout(location = 2) in uint color_a;

// flat out uint color_in;

uniform vec2 camera_pos;
uniform vec2 camera_size;

out float vert_id;
out float instance_id;
out vec2 tex_uv;


const vec2 tex_uvs[4] = vec2[4](
    vec2(0.0, 0.0),
    vec2(1.0, 0.0),
    vec2(1.0, 1.0),
    vec2(0.0, 1.0)
);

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
    vert_id = float(gl_VertexID);
    instance_id = float(gl_InstanceID);

    tex_uv = tex_uvs[gl_VertexID];

    float char_index = float(gl_InstanceID);
    float char_shift = char_index*13.0;
    // float char_shift = 100.0;
    
    

    vec2 pos_i = vec2(pos_size_i.x, pos_size_i.y);
    // pos_i.y += char_index;
    vec2 size_i = vec2(pos_size_i.z, pos_size_i.w);

    vec3 pos_scale = pos_a;
    pos_scale.x *= size_i.x;
    pos_scale.y *= size_i.y;

    vec3 pos_box_shift = pos_scale;
    pos_box_shift.x += pos_i.x + char_shift;
    pos_box_shift.y += pos_i.y;
    // pos_box_shift.y += float(gl_InstanceID);
    // pos_box_shift.y += 100;
    // pos_box_shift.y += char_shift;
    // pos_box_shift.y = pos_box_shift.y + char_shift*10.0;

    // vec3 pos = position_transform(pos_a, camera_pos, camera_size);
    vec3 pos = position_transform(pos_box_shift, camera_pos, camera_size);



    // color_in = color_a;

    // vec4 pos = vec4(pos_a, 1.0);
    // gl_Position = view * pos;
    // gl_Position = camera_pos_with_offset;
    // gl_Position = I * vec4(pos_a, 1.0);
    // gl_Position = camera_mat * vec4(pos_a, 1.0);
    // gl_Position = camera_view_matrix * vec4(pos_a, 1.0);
    gl_Position = vec4(pos, 1.0);
}