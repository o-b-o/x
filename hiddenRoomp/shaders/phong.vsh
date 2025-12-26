        #version 330 core
        layout(location = 0) in vec3 position;
        layout(location = 1) in vec3 normal;

        out vec3 FragPos;
        out vec3 Normal;
        out vec2 TexCoords;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        void main()
        {
            FragPos = vec3(model * vec4(position, 1.0));
            Normal = mat3(model) * normal;

            vec3 normalized = normalize(position);
            TexCoords.x = 0.5 + atan(normalized.z, normalized.x) / (2.0 * 3.14159);
            TexCoords.y = 0.5 - asin(normalized.y) / 3.14159;

            gl_Position = projection * view * model * vec4(position, 1.0);
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec3 FragPos;
        in vec3 Normal;
        in vec2 TexCoords;

        out vec4 FragColor;

        uniform vec3 viewPos;
        uniform vec3 light1Pos;
        uniform vec3 light1Color;
        uniform bool light1On;
        uniform vec3 light2Pos;
        uniform vec3 light2Color;
        uniform bool light2On;

        uniform vec3 materialAmbient;
        uniform vec3 materialDiffuse;
        uniform vec3 materialSpecular;
        uniform float materialShininess;

        uniform sampler2D bumpMap;
        uniform sampler2D envMap;
        uniform bool useBumpMapping;
        uniform float bumpStrength;
        uniform bool useEnvMapping;

        vec3 getBumpedNormal(vec3 normal, vec2 uv)
        {
            if (!useBumpMapping) return normal;

            float texelSize = 1.0 / 512.0;
            float h0 = texture(bumpMap, uv).r;
            float hU = texture(bumpMap, uv + vec2(texelSize, 0.0)).r;
            float hV = texture(bumpMap, uv + vec2(0.0, texelSize)).r;

            float dU = (hU - h0) * bumpStrength;
            float dV = (hV - h0) * bumpStrength;

            vec3 normalized = normalize(FragPos);
            vec3 tangent = normalize(vec3(-normalized.z, 0.0, normalized.x));
            vec3 bitangent = cross(normal, tangent);

            vec3 perturbedNormal = normalize(
                tangent * (-dU) +
                bitangent * (-dV) +
                normal * 1.0
            );

            return perturbedNormal;
        }

        vec3 getEnvironmentColor(vec3 reflectDir)
        {
            float u = 0.5 + atan(reflectDir.z, reflectDir.x) / (2.0 * 3.14159);
            float v = 0.5 - asin(reflectDir.y) / 3.14159;
            return texture(envMap, vec2(u, v)).rgb;
        }

        void main()
        {
            vec3 norm = normalize(Normal);
            norm = getBumpedNormal(norm, TexCoords);
            vec3 viewDir = normalize(viewPos - FragPos);

            vec3 baseColor;
            if (useEnvMapping) {
                vec3 reflectDir = reflect(-viewDir, norm);
                baseColor = getEnvironmentColor(reflectDir);
            } else {
                baseColor = materialDiffuse;
            }

            vec3 ambient = materialAmbient;
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);

            if (light1On) {
                vec3 lightDir1 = normalize(light1Pos - FragPos);
                float diff1 = max(dot(norm, lightDir1), 0.0);
                diffuse += light1Color * (diff1 * baseColor);

                vec3 halfwayDir1 = normalize(lightDir1 + viewDir);
                float spec1 = pow(max(dot(norm, halfwayDir1), 0.0), materialShininess);
                specular += light1Color * (spec1 * materialSpecular);
            }

            if (light2On) {
                vec3 lightDir2 = normalize(light2Pos - FragPos);
                float diff2 = max(dot(norm, lightDir2), 0.0);
                diffuse += light2Color * (diff2 * baseColor);

                vec3 halfwayDir2 = normalize(lightDir2 + viewDir);
                float spec2 = pow(max(dot(norm, halfwayDir2), 0.0), materialShininess);
                specular += light2Color * (spec2 * materialSpecular);
            }

            vec3 result = ambient + diffuse + specular;
            FragColor = vec4(result, 1.0);
        }
    )
