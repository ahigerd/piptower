#ifndef PIP_NOISEPLANE_H
#define PIP_NOISEPLANE_H

#include "ecs/entity.h"
#include "texturebuffer.h"
#include <memory>

class MeshRenderer;

class NoisePlane : public Entity
{
public:
  NoisePlane();
  ~NoisePlane();

  std::unique_ptr<MeshRenderer> mr;
  TextureBuffer normalMap;
};

#endif
