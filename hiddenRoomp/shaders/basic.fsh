#version 330 core

out vec4 FragColor;

// Inputs from the vertex shader (interpolated)
in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

void main()
{
    // For now, let's just visualize the normals.
    // This is a great debugging trick.
    vec3 norm = normalize(Normal);
    FragColor = vec4(norm * 0.5 + 0.5, 1.0); // Map normal direction to RGB color
}
