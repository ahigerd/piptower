#include "diesper.h"
#include "glshader.h"
#include "scene.h"
#include "texturebuffer.h"
#include "ecs/meshrenderer.h"

static const float yOffset = 0.0211915f;

struct DiesperActions
{
  static auto play(const std::string& anim, float speed = 1.f)
  {
    return [anim, speed](Diesper* d) { d->rig.play(anim, speed); };
  }

  static auto setPose(const std::string& anim)
  {
    return [anim](Diesper* d) { d->rig.setPose(anim); };
  }

  static auto wait(float time)
  {
    return [time](Diesper* d) { d->waitTime = time; };
  }

  static void spin(Diesper* d) { d->startSpin(); }
};

const StateMachine<Diesper::States, Diesper::Actions, Diesper*> states({
  { Diesper::Start, {
    { Diesper::DestinationReached, Diesper::Idle, DiesperActions::play("idle") },
  }},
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
}, Diesper::Start);

Diesper::Diesper()
: DieBase("res/diesper.rig"), normalMap("res/diesper.normal.png"), state(states, this), waitTime(1), die(nullptr), targetZ(-21.5)
{
  transform.position = Vector3({{ 0, yOffset, -33.5 }});
  rig.onAnimationComplete = [this](const std::string& name){ onAnimationComplete(name); };
}

void Diesper::onStart(Scene* scene)
{
  Renderer* r = component<Renderer>();
  r->setShader(GLShader::loadCached("spider"));
  r->setUniform("glowStrength", 0.f);
  r->setUniform("glowColor", Vector3({{ 0, 1, 1 }}));
  r->setUniform("normalMap", &normalMap);

  state.setState(Start);
  targetZ = -21.5;
  rig.setPose("unfold");
  rig.play("walk", 4);

  DieBase::onStart(scene);
}

void Diesper::onUpdate(float deltaTime)
{
  DieBase::updateOutline(deltaTime);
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

  switch (state.state()) {
  case Start:
  case Walking:
    transform.position.z() += 4.28f * 2 * deltaTime;
    if (transform.position.z() > targetZ) {
      state.action(DestinationReached);
      std::cerr << state.state() << std::endl;
      //state.setState(Fold);
      //play("unfold", -1);
    }
    [[fallthrough]];
  case UnfoldWait:
    transform.position.y() = yOffset;
    break;
  case Unfold:
    transform.position.y() = yOffset + 2 - rig.animationTime() * 4;
    break;
  case Waiting:
    transform.position.y() = yOffset + 2;
    break;
  case Fold:
    transform.position.y() = yOffset + rig.animationTime() * 4;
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
