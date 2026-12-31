in vec3 fragPos;
in vec3 fragNorm;
//in vec2 fragUV;
in vec4 lightPos;
in vec2 shadowTexelSize;

uniform vec3 lightDir;
uniform vec3 viewDir;
uniform vec3 cameraPos;
uniform vec3 color;
uniform vec3 specular;
uniform float shiny;
uniform sampler2D shadowMap;
uniform float outlined;

layout(location = 0) out vec4 fragColor;
layout(location = 1) out float outlineMask;
