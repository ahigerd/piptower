#include "diesper.h"
#include "glshader.h"
#include "scene.h"
#include "texturebuffer.h"
#include "ecs/meshrenderer.h"

struct DiesperActions
{
  static auto play(const std::string& anim, float speed = 1.f)
  {
    return [anim, speed](Diesper* d) { d->play(anim, speed); };
  }

  static auto wait(float time)
  {
    return [time](Diesper* d) { d->waitTime = time; };
  }

  static void spin(Diesper* d) { d->startSpin(); }
};

const StateMachine<Diesper::States, Diesper::Actions, Diesper*> states({
  { Diesper::Waiting, {
    { Diesper::TimeElapsed, Diesper::Unfold, DiesperActions::play("unfold") },
  }},
  { Diesper::Unfold, {
    { Diesper::AnimComplete, Diesper::UnfoldWait, DiesperActions::wait(1) },
  }},
  { Diesper::UnfoldWait, {
    { Diesper::TimeElapsed, Diesper::Walking, DiesperActions::play("walk", 2) },
  }},
  { Diesper::Fold, {
    { Diesper::AnimComplete, Diesper::Spinning, DiesperActions::spin },
  }},
}, Diesper::Waiting);

class DiesperRenderer : public DieRendererBase
{
public:
  DiesperRenderer(Entity* entity)
  : DieRendererBase(entity, Mesh::loadCached("res/diesper.obj")), normalMap("res/diesper.normal.png")
  {
    setShader(GLShader::loadCached("spider"));
  }

  void onRender(Scene* scene, BoundShader* shader)
  {
    // If no mesh, or no mesh loaded, don't draw anything
    if (!mesh || !*mesh)
      return;

    shader->setUniform<glUniformMatrix3fv>("normMtx", 1, GL_FALSE, entity->transform.normalMatrix());
    shader->setUniform<glUniform1f>("glowStrength", 0.f);
    shader->setUniform<glUniform3f>("glowColor", 0, 1.f, 1.f);

    normalMap.bind(GL_TEXTURE0);
    shader->setUniform<glUniform1i>("normalMap", 0);

    if (shapeName.empty()) {
      if (selectedMaterials)
        mesh->draw(shader, *selectedMaterials);
      else
        mesh->draw(shader);
    } else {
      if (selectedMaterials)
        mesh->draw(shapeName, shader, *selectedMaterials);
      else
        mesh->draw(shapeName, shader);
    }
  }

  TextureBuffer normalMap;
};

Diesper::Diesper()
: DieBase("res/diesper.rig"), state(states, this), waitTime(1), die(nullptr)
{
  transform.position = Vector3({{ 0, 3, -21.5 }});
}

MeshRenderer* Diesper::createMeshRenderer(Entity* bone, Mesh* mesh)
{
  return new DiesperRenderer(bone);
}

void Diesper::start(Scene* scene)
{
  state.setState(Waiting);
  Rig::start(scene);
  setOutline(2, Vector4({{ 0, 1, 1, 1 }}));
}

void Diesper::update(float deltaTime)
{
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
  setOutline(ow + 1, Vector4({{ 0, 1, 1, 1.f - ow * .75f }}));
  if (state.state() == Spinning) {
    DieBase::updateSpin(deltaTime, 0, transform.position);
    return;
  }

  if (waitTime > 0) {
    waitTime -= deltaTime;
    if (waitTime < 0) {
      state.action(TimeElapsed);
    }
  }

  updateAnimation(deltaTime);

  static const float yOffset = 0.0211915f;

  switch (state.state()) {
  case Walking:
    transform.position.z() += 4.28f * deltaTime;
    if (transform.position.z() > -10) {
      state.setState(Fold);
      play("unfold", -1);
    }
  case UnfoldWait:
    transform.position.y() = yOffset;
    break;
  case Unfold:
    transform.position.y() = yOffset + 2 - animationTime() * 4;
    break;
  case Waiting:
    transform.position.y() = yOffset + 2;
    break;
  case Fold:
    transform.position.y() = yOffset + animationTime() * 4;
  default:
    break;
  }

  /* // uncomment to find values of the above y offset constant
  auto a = tightAABB();
  float yOffset = transform.position.y() - a.y;
  transform.position.y() = yOffset - 0.1f; // shove it into the ground a bit intentionally
  */
}

void Diesper::onAnimationComplete(const std::string& name)
{
  //std::cerr << "complete " << name << " " << int(state.state()) << std::endl;
  state.action(AnimComplete);
}

void Diesper::startSpin()
{
  newSpin();
}
