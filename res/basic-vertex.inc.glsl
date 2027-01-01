void basicVertex(vec3 pos) {
  shadowTexelSize = 1.0 / vec2(textureSize(shadowMap, 0));

  vec4 world = model * vec4(pos, 1.0);
  fragPos = world.xyz;
  fragNorm = normalize(normMtx * norm);
  //fragUV = uv;
  lightPos = light * vec4(world.xyz + fragNorm * 0.03f, 1.0f);
  gl_Position = proj * view * world;
}

void basicVertex() {
  basicVertex(pos);
}
