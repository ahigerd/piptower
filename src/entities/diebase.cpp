#include "diebase.h"
#include "glshader.h"
#include "mesh.h"
#include <cstdlib>

DieBase::DieBase(const std::string& rigPath)
: rig(this, rigPath), meshRenderer(this, rig.mesh()), state(Idle), recallTime(0), rollTime(0), rollValue(-1)
{
  // initializers only
}

void DieBase::onStart(Scene* scene)
{
  component<Renderer>()->setShader(GLShader::loadCached("die"));
  origin = transform.position;
  newSpin();
}

void DieBase::updateSpin(float deltaTime, float alpha, const Vector3& targetVec)
{
  if (alpha <= 0.0f) {
    transform.orientation = Transform::fromAxisAngle(angleVec, deltaTime * 10.f) * transform.orientation;
    transform.orientation.normalize();
    return;
  }

  float rev = 1.0f - alpha;
  float ease = std::sqrt(alpha);
  float easeRev = rev * rev;

  if (state == Recalling) {
    transform.position = Transform::lerp(ease, jumpDest, origin);
  } else {
    transform.position = Transform::lerp(ease, origin, jumpDest);
  }
  transform.position.y() += 16 * (rev - easeRev);

  Vector4 axisRot = Transform::fromToRotation(localAxis, targetVec, Pip::vRight);
  float mix = std::clamp(deltaTime * ease * 10.0f, 0.0f, 1.0f);
  localAxis.rotate(Transform::slerp(mix, Vector4::identity(), axisRot));
  localAxis.normalize();

  transform.orientation = transform.orientation * Transform::fromAxisAngle(localAxis, deltaTime * 50.f * easeRev);
  transform.orientation.normalize();

  mix = std::clamp(deltaTime / (rev + deltaTime * 0.5f), 0.0f, 1.0f);
  Vector3 n = targetVec.rotated(transform.orientation);
  Vector4 r = Transform::slerp(mix, Vector4::identity(), Transform::fromToRotation(n, Pip::vUp, Pip::vRight));

  transform.orientation = r * transform.orientation;
  transform.orientation.normalize();
}

void DieBase::updateOutline(float deltaTime)
{
  MeshRenderer* mr = dynamic_cast<MeshRenderer*>(component<Renderer>());
  if (selected) {
    if (outlineDir) {
      outlineTime -= deltaTime * 4;
      if (outlineTime < 0) {
        outlineTime *= -1;
        outlineDir = false;
      }
    } else {
      outlineTime += deltaTime * 4;
      if (outlineTime > 1) {
        outlineTime = 1 - (outlineTime - 1);
        outlineDir = true;
      }
    }
    float ow = outlineTime;
    if (mr)
      mr->setOutline(ow + 1, Vector4({{ 0, 1, 1, 1.f - ow * .75f }}));
  } else if (hovered) {
    if (mr)
      mr->setOutline(2, Vector4({{ 0, 1, 1, .5f }}));
  } else {
    if (mr)
      mr->setOutline(0);
  }
}

void DieBase::onUpdate(float deltaTime)
{
  if (state == Rolling || state == Recalling) {
    hovered = false;
    selected = false;
  } else {
    updateOutline(deltaTime);
  }

  //if (isDisabled())
  //  return;

  if (state == Recalling) {
    recallTime -= deltaTime;
    if (recallTime <= 0) {
      recallTime = 0;
      state = Idle;
    }

    float t = 1.f - recallTime * 4.f;
    float invT = 1.f - t;

    transform.position.z() = origin.z() - 5 * invT;
    transform.position.y() = origin.y() + 8 * (t - t * t) - invT;
    return;
  }

  if (state == Rolled) {
    return;
  }

  if (state == Idle) {
    updateSpin(deltaTime, 0, targetVec);
    return;
  }

  if (rollTime > 0) {
    rollTime -= deltaTime;
    if (rollTime <= 0) {
      rollTime = 0;
      state = Rolled;
    }
  }

  updateSpin(deltaTime, 1.0f - rollTime, targetVec);
}

void DieBase::reset()
{
  // base implementation does nothing
}

void DieBase::newSpin()
{
  float z = (std::rand() / float(RAND_MAX)) * 2.f - 1.f;
  float t = (std::rand() / float(RAND_MAX)) * 2.f * M_PI;
  float r = std::sqrt(1.f - z * z);
  angleVec = Vector3({{ r * std::cos(t), r * std::sin(t), z }});
  setGlow(0);
  reset();
}

void DieBase::roll(const Vector3& destPos)
{
  if (state != Idle) {
    return;
  }
  state = Rolling;
  jumpDest = destPos;
  rollTime = 1;
  rollValue = std::rand() % 6;

  static Vector3 axis[] = { Pip::vRight, Pip::vForward, Pip::vUp, Pip::vDown, Pip::vBack, Pip::vLeft };
  targetVec = axis[rollValue];
  newSpin();
  localAxis = angleVec;
}

void DieBase::recall()
{
  if (state == Rolled) {
    state = Recalling;
    recallTime = 0.25f;
    rollValue = -1;
    newSpin();
  }
}

int DieBase::value() const
{
  if (state != Rolled)
    return 0;
  return rollValue + 1;
}

void DieBase::setGlow(float level, bool isSecond)
{
  Renderer* r = component<Renderer>();
  if (!r)
    return;
  r->setUniform("glowStrength", level);
  if (isSecond) {
    r->setUniform("glowColor", Vector3({{ 1.f, 0.4f, 0.f }}));
  } else {
    r->setUniform("glowColor", Vector3({{ 0.f, 1.f, 1.f }}));
  }
}

void DieBase::setMaterials(const Pip::MaterialSet* mats)
{
  MeshRenderer* r = dynamic_cast<MeshRenderer*>(component<Renderer>());
  if (!r)
    return;
  r->selectedMaterials = mats;
}

void DieBase::enterEvent(Pip::MouseEvent* event)
{
  hovered = true;
}

void DieBase::leaveEvent(Pip::MouseEvent* event)
{
  hovered = false;
}

void DieBase::mouseDownEvent(Pip::MouseEvent* event)
{
  selected = true;
}
