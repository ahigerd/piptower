#version 300 es
precision highp float;

#include "fragment-vars.glsl.inc"
in vec3 modelPos;
uniform float glowStrength;
uniform vec3 glowColor;

#include "basic.fragment.glsl.inc"

void main() {
  fragColor = basicRender();

  if (glowStrength > 0.0f) {
    float glow = max(length(modelPos) - 1.0f, 0.0f) * glowStrength;
    glow *= glow;
    fragColor = vec4(fragColor.xyz * (2.f - glow) * 0.5f + glowColor * glow, 1.0f);
  }
}
