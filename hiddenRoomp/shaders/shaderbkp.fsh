#version 330 core

out vec4 FragColor;

// Inputs from the vertex shader (interpolated for this specific fragment)
in vec3 FragPos;   // Fragment's position in world space
in vec3 Normal;    // Fragment's normal in world space
in vec2 TexCoords; // Fragment's texture coordinate

// We need a struct for materials and lights, just like in C++
struct Material {
    vec3 Ka; // Ambient
    vec3 Kd; // Diffuse
    vec3 Ks; // Specular
    float shininess;
};

struct Light {
    vec3 position;
    vec3 color;
    float intensity;
    bool isOn;
};

// Uniforms from our C++ code
uniform vec3 viewPos;
uniform Light light1;
uniform Light light2;
uniform Light light3;
uniform Material material;

uniform bool ambientOn;
uniform bool diffuseOn;
uniform bool specularOn;

// A helper function to calculate one light's contribution
vec3 CalcLight(Light light, vec3 norm, vec3 fragPos, vec3 viewDir, vec3 baseColor)
{
    if (!light.isOn) {
        return vec3(0.0);
    }

    // Diffuse
    vec3 lightDir = normalize(light.position - fragPos);
    float diffFactor = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.intensity * diffFactor * light.color * baseColor;

    // Specular (Blinn-Phong)
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float specFactor = pow(max(dot(norm, halfwayDir), 0.0), material.shininess);
    vec3 specular = light.intensity * specFactor * light.color * material.Ks;

    return (diffuseOn ? diffuse : vec3(0.0)) + (specularOn ? specular : vec3(0.0));
}


void main()
{
    // Visualize the Normal vector
    vec3 norm = normalize(Normal);
    FragColor = vec4(norm * 0.5 + 0.5, 1.0);
    return;
    FragColor = vec4(normalize(FragPos), 1.0);
    return;
     vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light1.position - FragPos);
    float diffFactor = max(dot(norm, lightDir), 0.0);

    // Visualize the diffuse factor directly.
    // Bright areas are facing the light, dark areas are in shadow.
    FragColor = vec4(vec3(diffFactor), 1.0);
    return;
 /*
    // Test if the 'isOn' bools are arriving correctly.
    if (light1.isOn) {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0); // Show Red if Light 1 is ON
        return;
    }
    if (light2.isOn) {
        FragColor = vec4(0.0, 1.0, 0.0, 1.0); // Show Green if Light 2 is ON
        return;
    }
    if (light3.isOn) {
        FragColor = vec4(0.0, 0.0, 1.0, 1.0); // Show Blue if Light 3 is ON
        return;
    }

    // If all lights are off, show white
    FragColor = vec4(1.0, 1.0, 1.0, 1.0);
    return; // We stop here for this test

*/
 // For now, our base color is just a constant grey. We'll add textures later.
    vec3 baseColor = vec3(1.0, 1.0, 1.0);

    // Normalize the inputs
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    // Ambient component
    vec3 ambient = material.Ka * baseColor;

    // Calculate contribution from all lights
    vec3 lighting = vec3(0.0);
    lighting += CalcLight(light1, norm, FragPos, viewDir, baseColor);
    lighting += CalcLight(light2, norm, FragPos, viewDir, baseColor);
    lighting += CalcLight(light3, norm, FragPos, viewDir, baseColor);

    // Final color is ambient + diffuse/specular from all lights
    vec3 finalColor = (ambientOn ? ambient : vec3(0.0)) + lighting;

    FragColor = vec4(finalColor, 1.0);
}
