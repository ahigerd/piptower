#version 300 es
precision highp float;

layout(location = 0) in vec3 pos;
layout(location = 2) in mat4 model;

uniform mat4 light;

void main() {
  gl_Position = light * model * vec4(pos, 1.0);
}
