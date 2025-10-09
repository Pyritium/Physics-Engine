#version 330 core

layout (location = 0) in vec3 InPosition;
layout (location = 1) in vec3 InColor;
layout (location = 2) in vec3 InNormal;
layout (location = 3) in vec2 InTextureCoords;

out vec3 Color;
out vec3 Pos;
out vec3 Normal;
out vec2 TextureCoords;

uniform mat4 CamMatrix;
uniform mat4 model;
uniform vec3 Scale; // The scaling factor for each axis

void main()
{
    vec3 ScaledPos = InPosition * Scale;
    Pos = vec3(model * vec4(ScaledPos, 1.0f));

    // Transform the normal to the camera's view space
    Normal = mat3(transpose(inverse(model))) * InNormal;

    // Setting the position based on the matrices of the object
    gl_Position = CamMatrix * vec4(Pos, 1.0);

    Color = InColor;
    TextureCoords = InTextureCoords.st;
}