#version 330 core
// Stands for the position of the object we are defining for the shader
layout (location = 0) in vec3 aPos;
// Stands for the color that we are going to define, and send over to the frag file
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTex;
// Normals (Unnormalized format)
layout (location = 3) in vec3 aNormal;



// Outputs the color so that the frag file can get it
out vec3 color;

out vec2 texturec;

// Matrix value to calculate camera and then calculate colors of lighting etc based on everything in the values
uniform mat4 CamMatrix;
uniform mat4 model;

out vec3 Normal;
out vec3 Pos;



// Handles the position & scaling, as well as color setting
void main()
{
   Pos = vec3(model * vec4(aPos, 1.0f));
   // Setting the position based on the matrices of the object
   gl_Position = CamMatrix * vec4(Pos, 1.0);
   // Setting the color here in the function so frag can read it properly, and assigning it to the vertice
   color = aColor;
   // Setting the texture to the input texture
   texturec = aTex;
   Normal = aNormal;
};
