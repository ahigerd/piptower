#version 300 es

precision mediump float;

in vec4 pos;
in vec2 uvPos;
flat in int backFace;
uniform vec4 rotate;
uniform sampler2D backTex;
uniform sampler2D frontTex;
uniform sampler2D holoTex;
layout(location=0) out vec4 pixel;

const vec3 light = normalize(vec3(1, 1, 0));

vec3 hsv2rgb(vec3 c)
{
    vec4 K = vec4(1.0, 2.0 / 3.0, 1.0 / 3.0, 3.0);
    vec3 p = abs(fract(c.xxx + K.xyz) * 6.0 - K.www);
    return c.z * mix(K.xxx, clamp(p - K.xxx, 0.0, 1.0), c.y);
}

vec3 rot(vec3 p, vec4 r) {
  vec3 t = cross(r.xyz, p.xyz) + r.w * p.xyz;
  return p + 2.0 * cross(r.xyz, t);
}

void main() {
  vec3 normal = rot(vec3(0, 0, 1), rotate);
  float intensity = clamp((dot(light, normal) + 1.0) * 0.5, 0.0, 1.0);
  intensity = clamp(intensity * (1.0 - 0.1 * length(-light - pos.xyz)), 0.0, 1.0);
  if (backFace != 0) {
    pixel = texture(backTex, vec2(1.0 - uvPos.x, uvPos.y));
    pixel.xyz *= intensity;
    return;
  }
  vec4 front = texture(frontTex, vec2(uvPos.x, uvPos.y));

  float holoAlpha = texture(holoTex, uvPos).a;
  vec2 holoPos = uvPos * 0.8 + 0.1 + normal.xy * 0.02;
  vec3 a = rot(vec3(0, 0, 1) + vec3(uvPos, 0), rotate);
  float ref = length(a.xy) * 0.5;
  vec4 holo = texture(holoTex, holoPos);
  vec3 bump = rot(holo.xyz, rotate);
  vec4 holo2 = texture(holoTex, uvPos + 0.1 * bump.xy);
  ref += holo.r * (2.0 - holo.b) + holo.b; //  * 0.75;
  float s = clamp(0.4 + holo.g, 0.4, 1.0);
  float l = clamp(0.5 + holo.g, 0.5, 1.0);

  vec3 rgb = hsv2rgb(vec3(ref, s, l));
  float alpha = clamp(holoAlpha + front.a, 0.0, 1.0);
  pixel = vec4(rgb * alpha, alpha) * (1.0 - front.a) + front;
}
