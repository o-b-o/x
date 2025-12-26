#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

// Outputs for the fragment shader
out vec3 FragPos;   // The position of the fragment in world space
out vec3 Normal;    // The normal of the fragment in world space
out vec2 TexCoords; // The UV coordinate

// NEW: Matrices from our C++ code
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    // Transform vertex position to clip space
gl_Position = vec4(aPos * 0.2, 1.0); // Draw it small at the center



    // Calculate world space position and normal for lighting
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(model) * aNormal;
   // Normal = mat3(transpose(inverse(model))) * aNormal; // Correct way to transform normals

    // Pass texture coordinates through
    TexCoords = aTexCoords;
}
