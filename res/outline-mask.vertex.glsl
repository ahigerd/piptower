#version 300 es
precision highp float;

#include "vertex-vars.inc.glsl"

void main() {
  gl_Position = proj * view * model * vec4(pos, 1.0);
}
