#version 300 es
precision highp float;

uniform highp usampler2D mask;
uniform float width;
uniform vec4 color;

out vec4 fragColor;

void main() {
  ivec2 px = ivec2(gl_FragCoord.xy);
  uint pt = texelFetch(mask, px, 0).r;
  if (pt == 1u) {
    discard;
  }
  bool found = false;
  float w2 = width * width;
  for (int y = int(-width); y <= int(width); ++y) {
    int chord = int(floor(sqrt(w2 - float(y) * float(y))));
    for (int x = -chord; x <= chord; ++x) {
      uint tap = texelFetch(mask, ivec2(px.x + x, px.y + y), 0).r;
      if (tap == 1u) {
        found = true;
        break;
      }
    }
  }
  if (!found) {
    discard;
  }
  fragColor = color;
}
