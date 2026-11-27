#include "battlefield.h"
#include "ecs/meshrenderer.h"

Battlefield::Battlefield()
{
  mr = new MeshRenderer(this, "res/field.obj");
  mr->isBackground = true;
  transform.position.x() = 0;
  transform.position.y() = -1;
  transform.position.z() = -11.5;
}
