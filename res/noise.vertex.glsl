#version 300 es
precision highp float;

#include "vertex-vars.inc.glsl"
uniform float groundWidth;
uniform float groundHeight;

#include "basic-vertex.inc.glsl"

void main() {
  if (groundWidth > 0.0f && groundHeight > 0.0f) {
    float x = pos.x <= 0.0f ? 0.5f : groundWidth - 0.5f;
    float y = pos.z <= 0.0f ? 0.5f : groundHeight - 0.5f;
    basicVertex(vec3(x, 0.0, y));
  } else {
    basicVertex();
  }
}
