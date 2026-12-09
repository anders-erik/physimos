
#version 330 core

uniform float color;

out vec4 FragColor;


void main()
{
    float color_component = color;

    // FragColor = vec4(color_component, color_component, color_component, 1.0);
    // FragColor = vec4(0.0, 0.0, 0.0, 1.0);
    FragColor = vec4(0.0, 0.0, 0.0, 0.6);
    // FragColor = vec4(1.0, 0.1, 0.6, 1.0); // pink
}