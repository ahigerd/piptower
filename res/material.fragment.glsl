#version 300 es
precision highp float;

// Inputs from vertex shader
in vec3 fragPos;
in vec3 fragNorm;
//in vec2 fragUV;

// Material & Texture uniforms
uniform sampler2D uDiffuseMap;
uniform vec3 uBaseColor;      // Tint color (default: vec3(1.0))
uniform float uShininess;     // Specular power (e.g., 32.0)
uniform float uSpecularStrength; // Specular intensity (e.g., 0.5)

// Lighting & Camera uniforms
uniform vec3 uLightDir;       // Normalized direction FROM the light source
uniform vec3 uLightColor;     // Light RGB color
uniform vec3 uAmbientColor;   // Ambient light RGB color
uniform vec3 uViewPos;        // Camera position in world space

// Final output color
out vec4 fragColor;

void main() {
    // Sample texture and apply base color tint
    vec4 texColor = texture(uDiffuseMap, vTexCoord);
    vec3 albedo = texColor.rgb * uBaseColor;

    // Normalize interpolated normal and direction vectors
    vec3 norm = normalize(vNormal);
    vec3 lightDir = normalize(-uLightDir); // Direction TO the light
    vec3 viewDir = normalize(uViewPos - vFragPos);

    // 1. Ambient
    vec3 ambient = uAmbientColor * albedo;

    // 2. Diffuse (Lambertian)
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * uLightColor * albedo;

    // 3. Specular (Blinn-Phong)
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), uShininess);
    vec3 specular = uSpecularStrength * spec * uLightColor;

    // Combine results
    vec3 result = ambient + diffuse + specular;
    fragColor = vec4(result, texColor.a);
}
