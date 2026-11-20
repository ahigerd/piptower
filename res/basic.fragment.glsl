#version 300 es
precision highp float;

in vec3 fragPos;
in vec3 fragNorm;
//in vec2 fragUV;

uniform vec3 lightDir;
uniform vec3 cameraPos;
uniform vec3 color;

out vec4 fragColor;

void main() {
  float light = dot(fragNorm, normalize(lightDir));
  light = light * 0.3f;
  vec3 lightColor = vec3(light, light, light);

  vec3 viewDir = normalize(cameraPos - fragPos);
  vec3 halfDir = normalize(lightDir + viewDir);
  float spec = pow(max(dot(normalize(fragNorm), halfDir), 0.0), 50.0f);
  vec3 specular = 2.0f * vec3(spec, spec, spec);

  fragColor = vec4((color + lightColor + specular), 1.0f);
}
