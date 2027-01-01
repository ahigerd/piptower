#version 300 es
precision highp float;

layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 norm;
layout(location = 2) in mat4 model;
layout(location = 6) in mat3 normMtx;

uniform mat4 view;
uniform mat4 proj;
uniform mat4 light;
uniform sampler2D shadowMap;

out vec3 fragPos;
out vec3 fragNorm;
out vec4 lightPos;
//out vec2 fragUV;
out vec2 shadowTexelSize;

#include "basic-vertex.inc.glsl"

void main() {
  basicVertex();
}
