const vec2 POISSON[12] = vec2[](
  vec2(-0.326212, -0.405805), vec2(-0.840144, -0.073580),
  vec2(-0.695914,  0.457137), vec2(-0.203345,  0.620716),
  vec2( 0.962340, -0.194983), vec2( 0.473434, -0.480026),
  vec2( 0.519456,  0.767022), vec2( 0.185461, -0.893124),
  vec2( 0.507431,  0.064425), vec2( 0.896420,  0.412458),
  vec2(-0.321940, -0.932615), vec2(-0.791559, -0.597705)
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

  mat2 rot = ignRotation(gl_FragCoord.xy);
  float bias = 0.001;
  float surfaceDepth = p.z - bias;
  vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));

  int blockers = 0;
  float blockDepthSum = 0.0;

  for (int i = 0; i < 6; ++i) {
    vec2 offset = (rot * POISSON[i * 2]) * texelSize * 8.0;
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

  float visibility = 0.0;
  for (int i = 0; i < 12; ++i) {
    vec2 offset = (rot * POISSON[i]) * texelSize * penumbraRadius;
    float sampleDepth = texture(shadowMap, p.xy + offset).r;
    visibility += (surfaceDepth <= sampleDepth) ? 1.0 : 0.0;
  }

  return visibility / 12.0;
}

vec4 basicRender(vec3 norm) {
  vec3 normLight = normalize(lightDir);
  float light = max(dot(norm, normLight), 0.0);

  vec3 viewDir = normalize(cameraPos - fragPos);
  vec3 halfDir = normalize(normLight + viewDir);
  float spec = pow(max(dot(norm, halfDir), 0.0), shiny);
  vec3 specColor = 2.0 * spec * specular;

  float shadow = pcssShadow();
  vec3 diffuse = shadow * (light * color + specColor);
  return vec4(0.35 * color + diffuse, 1.0);
}

vec4 innerGlow(vec4 inputColor, vec3 modelPos, float glowStrength, vec3 glowColor)
{
  float glow = max(length(modelPos) - 1.0f, 0.0f) * glowStrength;
  glow *= glow;
  return vec4(inputColor.xyz * (2.f - glow) * 0.5f + glowColor * glow, inputColor.w);
}
