#version 300 es
precision highp float;

#include "fragment-vars.inc.glsl"
in vec3 modelPos;
uniform float glowStrength;
uniform vec3 glowColor;

#include "basic-fragment.inc.glsl"

void main() {
  fragColor = basicRender(normalize(fragNorm), color);
  if (glowStrength > 0.0f)
    fragColor = innerGlow(fragColor, modelPos, glowStrength, glowColor);
}
