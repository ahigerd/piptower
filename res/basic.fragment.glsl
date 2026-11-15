#version 300 es
precision highp float;

in vec3 fragPos;
in vec3 fragNorm;
//in vec2 fragUV;

uniform vec3 lightDir;

out vec4 fragColor;

void main() {
  float light = dot(fragNorm, normalize(lightDir));
  light = light * 0.4f + 0.6f;

  fragColor = vec4(light, light, light, 1.0f);
}
