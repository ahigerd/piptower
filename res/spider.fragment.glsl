#version 300 es
precision highp float;

#include "fragment-vars.inc.glsl"
in vec3 rawNorm;
in vec3 modelPos;
in vec2 fragUV;
in vec4 fragTangent;

in vec2 faceUV;
in mat3 faceTBN;
in float depth;
flat in int face;

uniform float glowStrength;
uniform vec3 glowColor;
uniform sampler2D normalMap;

#include "basic-fragment.inc.glsl"

const float PIP_SIZE = 0.17f;
const float PIP_SIZE_SQR = PIP_SIZE * PIP_SIZE;

vec3 pipPos() {
  if (face <= -1 || depth < 0.99) {
    return vec3(0, 0, 0);
  }

  // odd numbers have center pips
  if ((face & 1) == 1 && dot(faceUV, faceUV) < PIP_SIZE_SQR) {
    return vec3(faceUV, 1.0f);
  }

  if (face == 1) {
    return vec3(0, 0, 0);
  }

  vec2 proj = abs(faceUV);

  if (face == 6) {
    vec2 d = vec2(proj.x - 0.44f, faceUV.y);
    if (dot(d, d) < PIP_SIZE_SQR)
      return vec3(d.x * sign(faceUV.x), d.y, 1.0f);
  }

  if (face < 4 && !(faceUV.x * faceUV.y > 0.0f)) {
    return vec3(0, 0, 0);
  }

  vec2 d = proj - vec2(0.44f);
  if (dot(d, d) < PIP_SIZE_SQR)
    return vec3(d * sign(faceUV), 1.0f);

  return vec3(0, 0, 0);
}

void main() {
  vec3 c = color.rgb;
  vec3 N = normalize(fragNorm);
  vec3 mapN = vec3(0, 0, 0);
  vec3 pip = pipPos();
  mat3 TBN;
  if (pip.z > 0.0f) {
    c = vec3(2, 0, 0);
    vec3 P = vec3(pip.x, pip.y, -sqrt(PIP_SIZE * PIP_SIZE - dot(pip.xy, pip.xy)));
    mapN = normalize(-P);
    TBN = faceTBN;
  } else {
    mapN = texture(normalMap, fragUV).xyz * 2.0f - 1.0f;
    mapN.y = mapN.y * -1.0f;
    vec3 T = normalize(fragTangent.xyz);
    T = normalize(T - dot(T, N) * N);
    vec3 B = cross(N, T) * fragTangent.w;
    TBN = mat3(T, B, N);
  }

  fragColor = basicRender(normalize(TBN * mapN), c);
  if (glowStrength > 0.0f)
    fragColor = innerGlow(fragColor, modelPos, glowStrength, glowColor);
}
