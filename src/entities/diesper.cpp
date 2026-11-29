#include "diesper.h"

struct DiesperActions
{
  static auto play(const std::string& anim)
  {
    return [anim](Diesper* d) { d->play(anim); };
  }

  static auto wait(float time)
  {
    return [time](Diesper* d) { d->waitTime = time; };
  }
};

const StateMachine<Diesper::States, Diesper::Actions, Diesper*> states({
  { Diesper::Waiting, {
    { Diesper::TimeElapsed, Diesper::Unfold, DiesperActions::play("unfold") },
  }},
  { Diesper::Unfold, {
    { Diesper::AnimComplete, Diesper::UnfoldWait, DiesperActions::wait(1) },
  }},
  { Diesper::UnfoldWait, {
    { Diesper::TimeElapsed, Diesper::Walking, DiesperActions::play("walk") },
  }},
}, Diesper::Waiting);

Diesper::Diesper()
: Rig("res/diesper.rig"), waitTime(1), state(states, this)
{
  transform.position = Vector3({{ 0, -3, -21.5 }});
}

void Diesper::start(Scene* scene)
{
  state.setState(Waiting);
  Rig::start(scene);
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

  switch (state.state()) {
  case Walking:
    transform.position.z() += 2.14f * deltaTime;
  case UnfoldWait:
    transform.position.y() = 0.0211915f;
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
  state.action(AnimComplete);
}
