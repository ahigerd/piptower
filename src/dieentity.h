#ifndef PIP_DIEENTITY_H
#define PIP_DIEENTITY_H

#include "entity.h"
#include "mesh.h"

class DieEntity : public Entity
{
public:
  DieEntity();

  void update(float deltaTime) override;

private:
  static Mesh mesh;
  Vector3 angleVec;
};

#endif
