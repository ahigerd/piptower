#version 300 es
precision highp float;

layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 norm;
// layout(location = 2) in vec2 uv;

uniform vec3 translate;
uniform vec3 scale;

uniform mat4 model;
uniform mat3 normMtx;
uniform mat4 view;
uniform mat4 proj;

out vec3 fragPos;
out vec3 fragNorm;
//out vec2 fragUV;

void main() {
  vec4 world = model * vec4(pos, 1.0);
  fragPos = world.xyz;
  //fragNorm = normalize(mat3(model) * norm);
  //fragPos = pos * scale + translate;
  // fragNorm = normalize(normMtx * vec4(norm, 1.0)).xyz;
  fragNorm = normalize(normMtx * norm);
  //fragUV = uv;
  //gl_Position = proj * view * world;
  //gl_Position = vec4(pos * scale + translate, 1.0f);
  //gl_Position = proj * vec4(pos * scale + translate, 1.0f);
  gl_Position = proj * world;
}
