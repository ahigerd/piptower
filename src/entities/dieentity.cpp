#include "dieentity.h"
#include "glshader.h"
#include "mesh.h"
#include <cstdlib>

DieRendererBase::DieRendererBase(Entity* entity, const std::string& mesh)
: MeshRenderer(entity, mesh), selectedMaterials(nullptr), glow(0), isSecond(false)
{
  // initializers only
}

class DieRenderer : public DieRendererBase
{
public:
  DieRenderer(Entity* entity)
  : DieRendererBase(entity, "res/die.obj")
  {
    mouseIgnore = false;
    setShader(GLShader::loadCached("die"));
  }

  void onRender(Scene* scene, BoundShader* shader)
  {
    // If no mesh, or no mesh loaded, don't draw anything
    if (!mesh || !*mesh)
      return;

    glUniformMatrix3fv(shader->uniform("normMtx"), 1, GL_FALSE, entity->transform.normalMatrix());
    glUniform1f(shader->uniform("glowStrength"), glow);
    if (isSecond) {
      glUniform3f(shader->uniform("glowColor"), 1.f, 0.4f, 0);
    } else {
      glUniform3f(shader->uniform("glowColor"), 0, 1.f, 1.f);
    }
    if (selectedMaterials)
      mesh->draw(shader, *selectedMaterials);
    else
      mesh->draw(shader);
  }
};

DieEntity::DieEntity(int dieIndex)
: MouseButtonListener(this), state(Idle), dieIndex(dieIndex), recallTime(0), rollTime(0), rollValue(-1), glowTime(0)
{
  renderer = new DieRenderer(this);
}

void DieEntity::start(Scene*)
{
  origin = transform.position;
  newSpin();
}

void DieEntity::update(float deltaTime)
{
  if (renderer->isDisabled())
    return;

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
    if (comboPower > 0) {
      glowTime += deltaTime * 5;
      float threshold = 0.75f + comboPower * 0.25f;
      if (glowTime > threshold) {
        renderer->glow = threshold + std::sin(glowTime - threshold) * 0.5f;
      } else if (glowTime > 0 && comboPower > 0) {
        renderer->glow = glowTime;
      } else {
        renderer->glow = 0;
      }
    }
    return;
  }

  if (state == Idle) {
    transform.orientation = Transform::fromAxisAngle(angleVec, deltaTime * 10.f) * transform.orientation;
    transform.orientation.normalize();
    return;
  }

  if (rollTime > 0) {
    rollTime -= deltaTime;
    if (rollTime <= 0) {
      rollTime = 0;
      state = Rolled;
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
  if (dieIndex < 0)
    return;
  if (state == Idle)
    roll();
  else if (state == Rolled)
    recall();
}

void DieEntity::roll()
{
  if (state == Idle) {
    state = Rolling;
    rollTime = 1;
    rollValue = std::rand() % 6;
    comboPower = 0;
    glowTime = 0;
    renderer->glow = 0;

    static Vector3 axis[] = { Pip::vRight, Pip::vForward, Pip::vUp, Pip::vDown, Pip::vBack, Pip::vLeft };
    targetVec = axis[rollValue];
    newSpin();
    localAxis = angleVec;
  }
}

void DieEntity::recall()
{
  if (state == Rolled) {
    state = Recalling;
    recallTime = 0.25f;
    rollValue = -1;
    comboPower = 0;
    glowTime = 0;
    renderer->glow = 0;
    newSpin();
  }
}

void DieEntity::mouseUpEvent(Pip::MouseEvent*)
{
  // no-op
}

int DieEntity::value() const
{
  if (state != Rolled)
    return 0;
  return rollValue + 1;
}

void DieEntity::setCombo(int power, int index, bool isSecond)
{
  comboPower = power;
  comboIndex = index;
  isSecondCombo = isSecond;
  glowTime = -index;
  renderer->glow = 0;
  renderer->isSecond = isSecond;
}

void DieEntity::setRenderer(const std::function<DieRendererBase*(Entity*)>& factory)
{
  removeComponent<Renderer>();
  this->renderer = factory(this);
}

void DieEntity::setMaterials(const Pip::MaterialSet* mats)
{
  renderer->selectedMaterials = mats;
}
