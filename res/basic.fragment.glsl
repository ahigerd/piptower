#version 300 es
precision highp float;

#include "fragment-vars.inc.glsl"
#include "basic-fragment.inc.glsl"

void main() {
  fragColor = basicRender(normalize(fragNorm), color);
}
