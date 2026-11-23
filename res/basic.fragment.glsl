#version 300 es
precision highp float;

#include "fragment-vars.glsl.inc"
#include "basic.fragment.glsl.inc"

void main() {
  fragColor = basicRender();
}
