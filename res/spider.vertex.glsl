#version 300 es
precision highp float;

#include "vertex-vars.inc.glsl"
layout(location = 2) in vec2 uv;
out vec3 modelPos;
out vec2 fragUV;

#include "basic-vertex.inc.glsl"

void main() {
  modelPos = pos;
  fragUV = uv;
  basicVertex();
}
