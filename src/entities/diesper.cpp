#include "diesper.h"
#include "dieentity.h"
#include "scene.h"
#include "ecs/renderer.h"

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

Diesper::Diesper()
: Rig("res/diesper.rig"), state(states, this), waitTime(1), die(nullptr)
{
  transform.position = Vector3({{ 0, 3, -21.5 }});
}

void Diesper::start(Scene* scene)
{
  state.setState(Waiting);
  Rig::start(scene);

  die = new DieEntity(-1);
  die->setMaterials(&mesh()->materials());
  die->component<Renderer>()->setDisabled(true);
  scene->add(die);
}

void Diesper::update(float deltaTime)
{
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
  std::cerr << "complete " << name << " " << int(state.state()) << std::endl;
  state.action(AnimComplete);
}

void Diesper::startSpin()
{
  std::cerr << "startSpin" << std::endl;
  for (auto& bone : bones()) {
    bone->setDisabled(true);
  }
  die->transform.position = transform.position;
  die->component<Renderer>()->setDisabled(false);
}
