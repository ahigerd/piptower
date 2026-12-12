#ifndef PIP_BATTLEFIELD_H
#define PIP_BATTLEFIELD_H

#include "ecs/entity.h"
#include <memory>

class MeshRenderer;

class Battlefield : public Entity
{
public:
  Battlefield();

private:
  std::unique_ptr<MeshRenderer> mr;
};

#endif
