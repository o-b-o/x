 #version 330 core

// This shader now has NO inputs from the C++ side.
// It generates all data itself.

// Send a color to the fragment shader
out vec3 ourColor;

void main()
{
    // Use gl_VertexID to create a triangle
    if (gl_VertexID == 0) {
        gl_Position = vec4(-0.5, -0.5, 0.0, 1.0);
        ourColor = vec3(1.0, 0.0, 0.0); // Red
    } else if (gl_VertexID == 1) {
        gl_Position = vec4(0.5, -0.5, 0.0, 1.0);
        ourColor = vec3(0.0, 1.0, 0.0); // Green
    } else {
        gl_Position = vec4(0.0, 0.5, 0.0, 1.0);
        ourColor = vec3(0.0, 0.0, 1.0); // Blue
    }
}
