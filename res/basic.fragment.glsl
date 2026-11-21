#version 300 es
precision highp float;

in vec3 fragPos;
in vec3 fragNorm;
//in vec2 fragUV;
in vec4 lightPos;

uniform vec3 lightDir;
uniform vec3 cameraPos;
uniform vec3 color;
uniform vec3 specular;
uniform float shiny;
uniform sampler2D shadowMap;

out vec4 fragColor;

const vec2 POISSON[12] = vec2[](
  vec2(-0.326212, -0.405805), vec2(-0.840144, -0.073580),
  vec2(-0.695914,  0.457137), vec2(-0.203345,  0.620716),
  vec2( 0.962340, -0.194983), vec2( 0.473434, -0.480026),
  vec2( 0.519456,  0.767022), vec2( 0.185461, -0.893124),
  vec2( 0.507431,  0.064425), vec2( 0.896420,  0.412458),
  vec2(-0.321940, -0.932615), vec2(-0.791559, -0.597705)
);

void main() {
  float light = max(dot(fragNorm, normalize(lightDir)), 0.0f);
  vec3 lightColor = vec3(light, light, light);

  vec3 viewDir = normalize(cameraPos - fragPos);
  vec3 halfDir = normalize(lightDir + viewDir);
  float spec = pow(max(dot(normalize(fragNorm), halfDir), 0.0), shiny);
  vec3 specColor = 2.0f * spec * specular;

  float shadow = 1.0f;
  vec3 p = (lightPos.xyz / lightPos.w) * 0.5f + 0.5f;
  if (p.x >= 0.0f && p.x <= 1.0f && p.y >= 0.0f && p.y <= 1.0f && p.z <= 1.0f) {
    // Interleaved Gradient Noise
    float angle = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))) * 6.2831853;
    float s = sin(angle);
    float c = cos(angle);
    mat2 rot = mat2(c, -s, s, c);

    // adapted from Nvidia PCSS
    float bias = 0.001f;
    float surfaceDepth = p.z - bias;
    vec2 texelSize = 1.0f / vec2(textureSize(shadowMap, 0));

    int blockers = 0;
    float blockDepthSum = 0.0f;

    for (int i = 0; i < 6; ++i) {
      vec2 offset = (rot * POISSON[i * 2]) * texelSize * 8.0f;
      float d = texture(shadowMap, p.xy + offset).r;
      if (d < surfaceDepth) {
        blockDepthSum += d;
        blockers += 1;
      }
    }

    if (blockers > 0) {
      float blockDepth = blockDepthSum / float(blockers);

      float distanceRatio = max(surfaceDepth - blockDepth, 0.0f);
      float penumbraRadius = clamp(1.2f + distanceRatio * 180.0f, 1.2f, 15.0f);

      float visibility = 0.0f;
      for (int i = 0; i < 12; ++i) {
        vec2 offset = (rot * POISSON[i]) * texelSize * penumbraRadius;
        float sampleDepth = texture(shadowMap, p.xy + offset).r;
        visibility += (surfaceDepth <= sampleDepth) ? 1.0f : 0.0f;
      }
      shadow = visibility / 12.0f;
    }
  }

  vec3 diffuse = shadow * (light * color + specColor);
  fragColor = vec4(0.35 * color + diffuse, 1.0f);
}
