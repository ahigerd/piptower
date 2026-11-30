#version 300 es
precision highp float;

#include "vertex-vars.inc.glsl"
out vec3 modelPos;

void main() {
  modelPos = pos;
  vec4 world = model * vec4(pos, 1.0);
  fragPos = world.xyz;
  fragNorm = normalize(normMtx * norm);
  //fragUV = uv;
  lightPos = light * vec4(world.xyz + fragNorm * 0.03f, 1.0f);
  gl_Position = proj * view * world;
}
