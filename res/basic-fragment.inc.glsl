const vec2 POISSON[8] = vec2[](
  vec2(-0.7071,  0.7071),
  vec2( 0.0000, -0.8750),
  vec2( 0.5303,  0.5303),
  vec2( 0.8750,  0.0000),
  vec2(-0.6250,  0.0000),
  vec2( 0.3536, -0.3536),
  vec2( 0.0000,  0.3750),
  vec2(-0.1768, -0.1768)
);

// Interleaved Gradient Noise
float ignNoise(vec2 xy) {
  return fract(52.9829189 * fract(dot(xy, vec2(0.06711056, 0.00583715))));
}

// Rotations based on Interleaved Gradient Noise
mat2 ignRotation(vec2 xy) {
  float angle = ignNoise(xy) * 6.2831853;
  float s = sin(angle);
  float c = cos(angle);
  return mat2(c, -s, s, c);
}

// adapted from Nvidia PCSS
float pcssShadow() {
  vec3 p = (lightPos.xyz / lightPos.w) * 0.5 + 0.5;
  if (p.x < 0.0 || p.x > 1.0 || p.y < 0.0 || p.y > 1.0 || p.z > 1.0) {
    return 1.0;
  }

  float bias = 0.001;
  float surfaceDepth = p.z - bias;

  mat2 rotNoise = ignRotation(gl_FragCoord.xy);
  mat2 rot = mat2(rotNoise[0] * shadowTexelSize, rotNoise[1] * shadowTexelSize);

  int blockers = 0;
  float blockDepthSum = 0.0;

  for (int i = 0; i < 4; ++i) {
    vec2 offset = (rot * POISSON[i]) * 8.0;
    float d = texture(shadowMap, p.xy + offset).r;
    if (d < surfaceDepth) {
      blockDepthSum += d;
      blockers += 1;
    }
  }

  if (blockers == 0) {
    return 1.0;
  }

  float blockDepth = blockDepthSum / float(blockers);
  float distanceRatio = max(surfaceDepth - blockDepth, 0.0);
  float penumbraRadius = clamp(1.2 + distanceRatio * 180.0, 1.2, 15.0);

  rot *= penumbraRadius;

  float visibility = 0.0;
  for (int i = 0; i < 8; ++i) {
    vec2 offset = rot * POISSON[i];
    float sampleDepth = texture(shadowMap, p.xy + offset).r;
    visibility += (surfaceDepth <= sampleDepth) ? 1.0 : 0.0;
  }

  return visibility * 0.125f;
}

vec4 basicRender(vec3 norm, vec3 color) {
  outlineMask = outlined;

  vec3 normLight = normalize(lightDir);
  float light = max(dot(norm, normLight), 0.0);

  //vec3 viewDir = normalize(cameraPos - fragPos);
  vec3 halfDir = normalize(normLight + viewDir);
  float spec = pow(max(dot(norm, halfDir), 0.0), shiny);
  vec3 specColor = 2.0 * spec * specular;

  float shadow = light > 0.0f ? pcssShadow() : 0.0f;
  vec3 diffuse = shadow * (light * color + specColor);
  return vec4(0.35 * color + 0.65 * diffuse, 1.0);
}

vec4 innerGlow(vec4 inputColor, vec3 modelPos, float glowStrength, vec3 glowColor)
{
  float glow = max(length(modelPos) - 1.0f, 0.0f) * glowStrength;
  glow *= glow;
  return vec4(inputColor.xyz * (2.f - glow) * 0.5f + glowColor * glow, inputColor.w);
}
