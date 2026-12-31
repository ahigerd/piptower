#version 300 es
precision highp float;

#include "vertex-vars.inc.glsl"
layout(location = 2) in vec2 uv;
layout(location = 3) in vec4 tangent;
out vec3 rawNorm;
out vec3 modelPos;
out vec2 fragUV;
out vec4 fragTangent;

#include "basic-vertex.inc.glsl"

void main() {
  rawNorm = norm;
  modelPos = pos;
  fragUV = mod(pos.xy, 2.0f);
  fragTangent = tangent;
  basicVertex();
}
