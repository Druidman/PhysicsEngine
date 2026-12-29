#version 460 core
layout (location = 0) in vec3 aPos;

layout (binding = 0, std430) readonly buffer transform_ssbo {
    mat4 obj_transforms[];
};

void main()
{
    gl_Position = obj_transforms[gl_DrawID] * vec4(aPos, 1.0);
};