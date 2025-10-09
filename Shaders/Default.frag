#version 330 core
// Creating a 4D space for the color, ignoring the 4th dimension (as of now)
out vec4 FragColor;
// Getting the color from the outputted vertice shader file
in vec3 color;

in vec2 texturec;

in vec3 Normal;
in vec3 Pos;

uniform sampler2D tex0;

uniform vec4 LightColor;
uniform vec3 LightPos;
uniform vec3 CamPos;

void main()
{
    // Ambience lighting
    float ambient = 0.2f;
    vec3 normal = normalize(Normal);
    vec3 LightDirection = normalize(LightPos - Pos);
    // Diffuse lighting
    float diffuse = max(dot(normal, LightDirection), 0.0f);

    // Specular lighting
    float SpecularLight = 0.50f;
    vec3 ViewDirection = normalize(CamPos - Pos);
    vec3 ReflectionDirection = reflect(-LightDirection, normal);
    float SpecAmount = pow(max(dot(ViewDirection, ReflectionDirection), 0.0f), 8);
    float Specular = SpecAmount * SpecularLight;

    // Simply just setting the frags color to the color input from the vertice file which we get from the array we originally defined it in.
    FragColor = vec4(color, 1.0f);
};