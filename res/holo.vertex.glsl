#version 300 es

precision mediump float;

in vec3 position;
in vec2 uv;
uniform vec3 translate;
uniform vec3 scale;
uniform vec4 rotate;
out vec4 pos;
out vec2 uvPos;
flat out int backFace;

vec3 rot(vec3 p, vec4 r) {
  vec3 t = cross(r.xyz, p.xyz) + r.w * p.xyz;
  return p + 2.0 * cross(r.xyz, t);
}

void main() {
  uvPos = uv;
  backFace = rot(vec3(0, 0, 1), rotate).z > 0.0 ? 1 : 0;
  vec3 t = rot(position, rotate);
  gl_Position = vec4((t + translate) * scale, 1.0 - 1.0 * pos.w);
  pos = gl_Position;
}
