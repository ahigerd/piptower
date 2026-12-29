#include "noiseplane.h"
#include "glshader.h"
#include "simplexnoise.h"
#include "ecs/meshrenderer.h"

NoisePlane::NoisePlane()
{
  SimplexNoise noise(2, 3, 12.f);
  normalMap = noise.generateNormal(128, 128, 0, 2);
  mr.reset(new MeshRenderer(this, "res/field.obj"));
  mr->setShader(GLShader::loadCached("noise"));
  mr->setUniform("normalMap", &normalMap);
  mr->isBackground = true;
  transform.position.x() = 0;
  transform.position.y() = 0;
  transform.position.z() = -10.5;
}

NoisePlane::~NoisePlane()
{
}
