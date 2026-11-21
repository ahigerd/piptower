#include "dieentity.h"
#include "meshrenderer.h"
#include <cstdlib>

DieEntity::DieEntity()
: MouseButtonListener(this), spin(true), rollTime(0), rollValue(-1)
{
  mr = new MeshRenderer(this, "res/die.obj");
  mr->mouseIgnore = false;
  newSpin();
}

void DieEntity::update(float deltaTime)
{
  if (!spin)
    return;

  // idle spin
  if (rollValue < 0) {
    transform.orientation = Transform::fromAxisAngle(angleVec, deltaTime * 10.f) * transform.orientation;
    transform.orientation.normalize();
    return;
  }

  if (rollTime > 0) {
    rollTime -= deltaTime;
    if (rollTime <= 0) {
      spin = false;
      rollTime = 0;
    }
  }

  float ease = std::sqrt(1.f - rollTime);
  float easeRev = rollTime * rollTime;

  transform.position.y() = origin.y() + 16 * (rollTime - easeRev) - (1 - rollTime);

  Vector4 axisRot = Transform::fromToRotation(localAxis, targetVec, Pip::vRight);
  float mix = std::clamp(deltaTime * ease * 10.0f, 0.0f, 1.0f);
  localAxis.rotate(Transform::slerp(mix, Vector4::identity(), axisRot));
  localAxis.normalize();

  transform.orientation = transform.orientation * Transform::fromAxisAngle(localAxis, deltaTime * 50.f * easeRev);
  transform.orientation.normalize();

  mix = std::clamp(deltaTime / (rollTime + deltaTime * 0.5f), 0.0f, 1.0f);
  Vector3 n = targetVec.rotated(transform.orientation);
  Vector4 r = Transform::slerp(mix, Vector4::identity(), Transform::fromToRotation(n, Pip::vUp, Pip::vRight));

  transform.orientation = r * transform.orientation;
  transform.orientation.normalize();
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
    if (rollValue == -1)
      origin = transform.position;
    spin = true;
    rollTime = 1;
    rollValue = std::rand() % 6;

    static Vector3 axis[] = { Pip::vRight, Pip::vForward, Pip::vUp, Pip::vDown, Pip::vBack, Pip::vLeft };
    targetVec = axis[rollValue];
    newSpin();
    localAxis = angleVec;
  }
}

void DieEntity::mouseUpEvent(Pip::MouseEvent*)
{
  // no-op
}
