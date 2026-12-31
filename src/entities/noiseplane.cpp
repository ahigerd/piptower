#include "noiseplane.h"
#include "glshader.h"
#include "simplexnoise.h"
#include "ecs/meshrenderer.h"

NoisePlane::NoisePlane()
{
  SimplexNoise noise(::time(0), 3, 32.f);
  normalMap = noise.generateNormalTiled(256, 256, 0, 4);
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
