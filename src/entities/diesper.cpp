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

  static auto setPose(const std::string& pose, float time = 0.f)
  {
    return [pose, time](Diesper* d) { d->rig.tweenPose(pose, time); };
  }

  static auto wait(float time)
  {
    return [time](Diesper* d) { d->waitTime = time; };
  }

  static void spin(Diesper* d) { d->startSpin(); d->waitTime = 1.f; }
};

const StateMachine<Diesper::States, Diesper::Actions, Diesper*> states({
  { Diesper::Start, {
    { Diesper::DestinationReached, Diesper::Folding, DiesperActions::setPose("folded", 0.5f) },
  }},
  { Diesper::Folding, {
    { Diesper::TweenComplete, Diesper::Spinning, DiesperActions::spin },
  }},
  { Diesper::Spinning, {
    { Diesper::TimeElapsed, Diesper::Unfolding, DiesperActions::play("unfold") },
  }},
  { Diesper::Unfolding, {
    { Diesper::AnimComplete, Diesper::Idle, DiesperActions::play("idle") },
  }},
}, Diesper::Start);

Diesper::Diesper()
: DieBase("res/diesper.rig"), normalMap("res/diesper.normal.png"), state(states, this), waitTime(0), die(nullptr), targetZ(-21.5)
{
  transform.position = Vector3({{ 0, yOffset, -33.5 }});
  rig.onAnimationComplete = [this](const std::string& name){ onAnimationComplete(name); };
  rig.onTweenComplete = [this](const std::string& name){ onTweenComplete(name); };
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
  rig.setPose("idle");
  rig.play("walk", 4);

  DieBase::onStart(scene);
}

void Diesper::onUpdate(float deltaTime)
{
  DieBase::updateOutline(deltaTime);
  if (state.state() == Spinning) {
    DieBase::updateSpin(deltaTime * 2, 0, transform.position);
  } else {
    transform.orientation = Vector4::identity();
  }

  if (waitTime > 0) {
    waitTime -= deltaTime;
    if (waitTime < 0) {
      state.action(TimeElapsed);
    }
  }

  switch (state.state()) {
  case Start:
    transform.position.z() += 4.28f * 2 * deltaTime;
    if (transform.position.z() > targetZ) {
      transform.position.z() = targetZ;
      state.action(DestinationReached);
    }
    [[fallthrough]];
  case Idle:
    transform.position.y() = yOffset;
    break;
  case Folding:
    transform.position.y() = yOffset + rig.animationTime() * 8;
    break;
  case Spinning:
    transform.position.y() = yOffset + 4;
    break;
  case Unfolding:
    transform.position.y() = yOffset + 4 - rig.animationTime() * 8;
    break;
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

void Diesper::onTweenComplete(const std::string& name)
{
  state.action(TweenComplete);
}

void Diesper::startSpin()
{
  newSpin();
}
