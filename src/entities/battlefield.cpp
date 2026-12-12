#include "battlefield.h"
#include "ecs/meshrenderer.h"

Battlefield::Battlefield()
{
  mr.reset(new MeshRenderer(this, "res/field.obj"));
  mr->isBackground = true;
  transform.position.x() = 0;
  transform.position.y() = 0;
  transform.position.z() = -10.5;
}
