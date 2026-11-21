#version 300 es
precision highp float;

layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 norm;
// layout(location = 2) in vec2 uv;

uniform mat4 model;
uniform mat3 normMtx;
uniform mat4 view;
uniform mat4 proj;
uniform mat4 light;

out vec3 fragPos;
out vec3 fragNorm;
out vec4 lightPos;
//out vec2 fragUV;

void main() {
  vec4 world = model * vec4(pos, 1.0);
  fragPos = world.xyz;
  fragNorm = normalize(normMtx * norm);
  //fragUV = uv;
  lightPos = light * vec4(world.xyz + fragNorm * 0.03f, 1.0f);
  gl_Position = proj * view * world;
}
