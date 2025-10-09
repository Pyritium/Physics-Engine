#version 330 core

out vec4 FragColor;
in vec3 Color;
in vec3 Pos;

// Will be used to calculate colors w/ lighting
in vec3 Normal;
in vec2 TextureCoords;

uniform vec4 LightColor;
uniform vec3 LightPos;
uniform float Brightness;

uniform vec3 CamPos;
uniform float Shininess;
uniform sampler2D tex0;
uniform bool Textured;

void main()
{
     // Ambience lighting
    vec3 normal = normalize(Normal);
    vec3 LightDirection = normalize(LightPos - Pos);
    // Diffuse lighting
    float Diffuse = max(dot(normal, LightDirection), 0.0f);

    // Specular lighting
    float SpecularLight = 1.0f;
    vec3 ViewDirection = normalize(CamPos - Pos);
    vec3 ReflectionDirection = reflect(-ViewDirection, normal);
    float SpecAmount = pow(max(dot(ViewDirection, ReflectionDirection), 0.0f), Shininess);
    float Specular = SpecAmount * SpecularLight;

    // Attenuation
    float Constant = 0.25f;
    float Linear = .35f;
    float Quadratic = 0.0001f;

    float Distance = length(LightPos - Pos);
    float Attenuation = 1.0f / (Constant + Linear * Distance + Quadratic * (Distance * Distance));

    // Fog
    float FogStart = 900.0f;
    float FogEnd = 900.0f;
    vec3 FogColor = vec3(0.0f,0.0f,1.0f);

    float DistanceFromCamera = length(CamPos - Pos);
    float FogFactor = clamp((DistanceFromCamera - FogStart) / (FogEnd - FogStart), 0.0, 1.0);
    

    vec3 AttenuatedLightColor = LightColor.rgb * Attenuation;
    vec4 Lighting = vec4(AttenuatedLightColor * (Diffuse + Brightness + Specular), 1.0f);
    vec4 FoggedColor = mix(Lighting, vec4(FogColor, 1.0f), FogFactor);

	if (Textured) {
    // Apply the texture color (TextureCoords) if the object has a texture (Flag is true)
        FragColor = texture(tex0, TextureCoords) + vec4(Color, 1.0f) + FoggedColor;
    } 
    else {
        // Use a fallback color (Color) if the object does not have a texture (Flag is false)
        FragColor = vec4(Color, 1.0f) + FoggedColor;
    }
}