#ifndef PIP_BATTLEFIELD_H
#define PIP_BATTLEFIELD_H

#include "ecs/entity.h"

class MeshRenderer;

class Battlefield : public Entity
{
public:
  Battlefield();

private:
  MeshRenderer* mr;
};

#endif
