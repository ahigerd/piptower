#include "dieentity.h"
#include "meshrenderer.h"
#include <cstdlib>

DieEntity::DieEntity()
{
  MeshRenderer* mr = new MeshRenderer(this, "res/die.obj");

  float z = (std::rand() / float(RAND_MAX)) * 2.f - 1.f;
  float t = (std::rand() / float(RAND_MAX)) * 2.f * M_PI;
  float r = std::sqrt(1.f - z * z);
  angleVec = Vector3({{ r * std::cos(t), r * std::sin(t), z }});
}

void DieEntity::update(float deltaTime)
{
  transform.orientation = Transform::fromAxisAngle(angleVec, deltaTime * 10.f) * transform.orientation;
  transform.orientation.normalize();
}
