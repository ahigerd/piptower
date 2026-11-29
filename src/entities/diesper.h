#ifndef PIP_DIESPER_H
#define PIP_DIESPER_H

#include "ecs/rig.h"
#include "statemachine.h"

struct DiesperActions;

class Diesper : public Rig
{
  friend struct DiesperActions;
public:
  Diesper();

  void start(Scene* scene) override;
  void update(float deltaTime) override;

  enum States {
    Waiting,
    Unfold,
    UnfoldWait,
    Walking,
  };
  enum Actions {
    AnimComplete,
    TimeElapsed,
  };

protected:
  void onAnimationComplete(const std::string& name) override;

private:
  float waitTime;

  StateMachine<States, Actions, Diesper*> state;
};

#endif
