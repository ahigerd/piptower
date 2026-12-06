#version 300 es
precision highp float;

#include "vertex-vars.inc.glsl"
layout(location = 2) in vec2 uv;
layout(location = 3) in vec4 tangent;
out vec3 rawNorm;
out vec3 modelPos;
out vec2 fragUV;
out vec4 fragTangent;

out vec2 faceUV;
out mat3 faceTBN;
out float depth;
flat out int face;

#include "basic-vertex.inc.glsl"

void main() {
  rawNorm = norm;
  modelPos = pos;
  fragUV = uv;
  fragTangent = tangent;
  basicVertex();

  float v = max(max(abs(pos.x), abs(pos.y)), abs(pos.z));
  vec3 a = abs(norm);
  vec3 faceN = sign(norm) * (step(a.yzx, a.xyz) * step(a.zxy, a.xyz));
  vec3 faceT = vec3(faceN.y + faceN.z, 0.0, -faceN.x);
  vec3 faceB = cross(faceN, faceT);
  faceUV = vec2(dot(pos, faceT), dot(pos, faceB));
  faceTBN = normMtx * mat3(faceT, faceB, faceN);

  depth = v;
  if (v < 0.95) {
    face = -1;
  } else {
    face = int(round(3.5 + dot(faceN, vec3(-0.5, 2.5, -1.5))));
  }
}
