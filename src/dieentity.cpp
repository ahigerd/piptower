#include "dieentity.h"
#include "meshrenderer.h"
#include <cstdlib>

DieEntity::DieEntity()
: MouseButtonListener(this), spin(true), rollTime(0)
{
  mr = new MeshRenderer(this, "res/die.obj");
  newSpin();
}

void DieEntity::update(float deltaTime)
{
  if (spin) {
    if (rollTime > 0) {
      rollTime -= deltaTime;
      float t = 2 * rollTime;
      deltaTime *= (1.f + t);
      if (rollTime < 0)
        spin = false;
      transform.position.y() = origin.y() + 4 * (t * 2 - t * t);
    }
    transform.orientation = Transform::fromAxisAngle(angleVec, deltaTime * 10.f) * transform.orientation;
    transform.orientation.normalize();
  }
}

void DieEntity::newSpin()
{
  float z = (std::rand() / float(RAND_MAX)) * 2.f - 1.f;
  float t = (std::rand() / float(RAND_MAX)) * 2.f * M_PI;
  float r = std::sqrt(1.f - z * z);
  angleVec = Vector3({{ r * std::cos(t), r * std::sin(t), z }});
}

void DieEntity::mouseDownEvent(Pip::MouseEvent* event)
{
  if (!spin || rollTime <= 0) {
    spin = true;
    origin = transform.position;
    rollTime = 1;
    newSpin();
  }
}

void DieEntity::mouseUpEvent(Pip::MouseEvent* event)
{
}
