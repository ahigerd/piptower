#version 300 es
precision highp float;

uniform vec4 rect;

void main() {
  float x = (gl_VertexID & 1) == 0 ? rect.x : rect.z;
  float y = (gl_VertexID & 2) == 0 ? rect.y : rect.w;
  gl_Position = vec4(x, y, 0.0, 1.0);
}
