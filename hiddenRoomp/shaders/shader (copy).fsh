#version 330 core

out vec4 FragColor;

// Receive the color from the vertex shader
in vec3 ourColor;

void main()
{
    // Just use the interpolated color directly.
    FragColor = vec4(ourColor, 1.0);
}
