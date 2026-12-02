layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 norm;
// layout(location = 2) in vec2 uv;

uniform mat4 model;
uniform mat3 normMtx;
uniform mat4 view;
uniform mat4 proj;
uniform mat4 light;
uniform sampler2D shadowMap;

out vec3 fragPos;
out vec3 fragNorm;
out vec4 lightPos;
//out vec2 fragUV;
out vec2 shadowTexelSize;
