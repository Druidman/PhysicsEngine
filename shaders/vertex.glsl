#version 460 core
layout (location = 0) in vec3 aPos;

struct ObjectTransform {
    mat4 transform;
    vec4 color;
};

layout (binding = 0, std430) readonly buffer transform_ssbo {
    ObjectTransform objects[];
};

uniform mat4 view;
uniform mat4 projection;

out vec4 o_Color;

void main()
{
    gl_Position = projection * view * objects[gl_DrawID].transform * vec4(aPos, 1.0);
    o_Color = objects[gl_DrawID].color;
};