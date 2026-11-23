#include "dieentity.h"
#include "glshader.h"
#include "mesh.h"
#include "meshrenderer.h"
#include <cstdlib>

class DieRenderer : public MeshRenderer
{
public:
  DieRenderer(Entity* entity) : MeshRenderer(entity, "res/die.obj")
  {
    setShader(GLShader::loadCached("die"));
  }

  float glow;

  void onRender(Scene* scene, BoundShader* shader)
  {
    // If no mesh, or no mesh loaded, don't draw anything
    if (!mesh || !*mesh)
      return;

    glUniformMatrix3fv(shader->uniform("normMtx"), 1, GL_FALSE, entity->transform.normalMatrix());
    glUniform1f(shader->uniform("glowStrength"), glow);
    glUniform3f(shader->uniform("glowColor"), 0, 1.f, 1.f);
    mesh->draw(shader);
  }
};

DieEntity::DieEntity()
: MouseButtonListener(this), spin(true), recallTime(0), rollTime(0), rollValue(-1), glowTime(0)
{
  renderer = new DieRenderer(this);
  renderer->mouseIgnore = false;
  renderer->glow = 2.0f;
}

void DieEntity::start()
{
  origin = transform.position;
  newSpin();
}

void DieEntity::update(float deltaTime)
{
  glowTime += deltaTime * 10;
  renderer->glow = 1.0f + std::sin(glowTime);

  if (recallTime > 0) {
    recallTime -= deltaTime;
    if (recallTime <= 0)
      recallTime = 0;

    float t = 1.f - recallTime * 4.f;
    float invT = 1.f - t;

    transform.position.z() = origin.z() - 5 * invT;
    transform.position.y() = origin.y() + 8 * (t - t * t) - invT;
    return;
  }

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

  transform.position.z() = origin.z() - 5 * ease;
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
  if (!spin && rollTime <= 0) {
    recallTime = 0.25f;
    transform.position = origin;
    spin = true;
    rollValue = -1;
    newSpin();
    return;
  }
  if (!spin || rollTime <= 0) {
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
