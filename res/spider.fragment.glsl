#version 300 es
precision highp float;

#include "fragment-vars.inc.glsl"
in vec3 rawNorm;
in vec3 modelPos;
in vec2 fragUV;
in vec4 fragTangent;
uniform float glowStrength;
uniform vec3 glowColor;
uniform sampler2D normalMap;

#include "basic-fragment.inc.glsl"

const float PIP_SIZE = 0.085f;
const float PIP_SIZE_SQR = PIP_SIZE * PIP_SIZE;

vec3 pipPos(int side) {
  if (side <= -1) {
    return vec3(0, 0, 0);
  }

  if ((side & 1) == 1) {
    // odd numbers have center pips
    vec2 d = fragUV - vec2(0.5f);
    if (dot(d, d) < PIP_SIZE_SQR)
      return vec3(d, 1.0f);
  }

  if (side == 1) {
    return vec3(0, 0, 0);
  }

  vec2 uv = vec2(fragUV.x - 0.5f, fragUV.y - 0.5f);
  vec2 proj = abs(uv) + 0.5f;

  if (side == 6) {
    vec2 d = vec2(proj.x - 0.72f, uv.y);
    if (dot(d, d) < PIP_SIZE_SQR)
      return vec3(d.x * sign(uv.x), d.y, 1.0f);
  }

  if (side < 4 && !(uv.x * uv.y > 0.0f)) {
    return vec3(0, 0, 0);
  }

  vec2 d = proj - vec2(0.72f);
  if (dot(d, d) < PIP_SIZE_SQR)
    return vec3(d * sign(uv), 1.0f);

  return vec3(0, 0, 0);
}

int side(vec3 pos, vec3 norm) {
  float v = max(max(abs(pos.x), abs(pos.y)), abs(pos.z));
  if (v < 0.95f) {
    return -1;
  }
  if (norm.y > 0.5f) {
    return 6;
  } else if (norm.y < -0.5f) {
    return 1;
  } else if (norm.z > 0.5f) {
    return 2;
  } else if (norm.z < -0.5f) {
    return 5;
  } else if (norm.x > 0.5f) {
    return 3;
  } else {
    return 4;
  }
}

void main() {
  vec3 c = color.rgb;
  vec3 N = normalize(fragNorm);
  vec3 mapN = vec3(0, 0, 0);
  vec3 pip = pipPos(side(modelPos, rawNorm));
  if (pip.z > 0.0f) {
    c = vec3(2, 0, 0);
    vec3 P = vec3(pip.x, pip.y, -sqrt(PIP_SIZE * PIP_SIZE - dot(pip.xy, pip.xy)));
    mapN = normalize(-P);
  } else {
    mapN = texture(normalMap, fragUV).xyz * 2.0f - 1.0f;
    mapN.y = mapN.y * -1.0f;
  }

  vec3 T = normalize(fragTangent.xyz);
  T = normalize(T - dot(T, N) * N);
  vec3 B = cross(N, T) * fragTangent.w;
  mat3 TBN = mat3(T, B, N);
  fragColor = basicRender(normalize(TBN * mapN), c);
  if (glowStrength > 0.0f)
    fragColor = innerGlow(fragColor, modelPos, glowStrength, glowColor);
}
