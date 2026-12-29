#version 300 es
precision highp float;

#include "fragment-vars.inc.glsl"
in vec3 rawNorm;
in vec3 modelPos;
in vec2 fragUV;
in vec4 fragTangent;

uniform sampler2D normalMap;

#include "basic-fragment.inc.glsl"

void main() {
  vec3 c = color.rgb;
  vec3 N = normalize(fragNorm);
  vec3 mapN = texture(normalMap, mod((fragUV * 2.0f), 2.0f)).xyz * 2.0f - 1.0f;
  mapN.y = mapN.y * -1.0f;
  vec3 T = normalize(fragTangent.xyz);
  T = normalize(T - dot(T, N) * N);
  vec3 B = cross(N, T) * fragTangent.w;
  mat3 TBN = mat3(T, B, N);

  fragColor = basicRender(normalize(TBN * mapN), c);
  //fragColor = vec4(texture(normalMap, fragUV).xyz, 1.0f);
}

