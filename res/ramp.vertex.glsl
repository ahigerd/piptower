#version 300 es
precision mediump float;

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 color;
uniform vec2 translate;
uniform vec2 scale;

out vec4 vertexColor;

void main()
{
  gl_Position = vec4(pos, 1.0f);
  //gl_Position = vec4(pos * scale + translate, 0.0f, 1.0f);
  vertexColor = vec4(color, 1.0f);
}
