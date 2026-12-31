#version 300 es
precision highp float;

#include "fragment-vars.inc.glsl"
in vec3 rawNorm;
in vec3 modelPos;
in vec2 fragUV;
in vec4 fragTangent;

uniform sampler2D normalMap;

#include "basic-fragment.inc.glsl"

const vec3 oc = vec3(0.8f, 0.7f, 0.6f);
const vec3 oc2 = vec3(0.97f, 0.95f, 1.0f);

void main() {
  vec2 uv = (fragPos.xz / 4.0f);
  vec4 tex = texture(normalMap, vec2(uv.x, uv.y - fragPos.y * 0.1f));
  float texHeight = tex.a;
  float height = texHeight * 0.1f + fragPos.y * 0.1f;
  vec3 c = color.rgb;
  if (height < 0.1f) {
    float hv = height * 10.0f;
    hv *= hv;
    c = mix(c, oc, hv);
  } else {
    float hv = (height - 0.1f) * 6.0f;
    hv = clamp(0.0f, 1.0f, hv);
    c = mix(oc, oc2, hv);
  }

  vec3 N = normalize(fragNorm);
  vec3 mapN = tex.xyz * 2.0f - 1.0f;
  mapN.y = mapN.y * -1.0f;
  float flatten = smoothstep(0.0f, 1.0f, fragPos.y * 0.5f) * 0.5f;
  mapN = normalize(mix(mapN, vec3(0, 0, 1), flatten));

  vec3 T = vec3(1, 0, 0);
  T = normalize(T - dot(T, N) * N);
  vec3 B = normalize(vec3(0.0f, -0.1f, 0.25f));
  mat3 TBN = mat3(T, B, N);

  fragColor = basicRender(normalize(TBN * mapN), c);
}

