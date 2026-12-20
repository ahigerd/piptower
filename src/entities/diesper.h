#ifndef PIP_DIESPER_H
#define PIP_DIESPER_H

#include "diebase.h"
#include "statemachine.h"
#include "texturebuffer.h"

struct DiesperActions;
class DieEntity;

class Diesper : public DieBase
{
  friend struct DiesperActions;
public:
  Diesper();

  void onStart(Scene* scene) override;
  void onUpdate(float deltaTime) override;

  enum States {
    Start,
    Folding,
    Spinning,
    Unfolding,
    Idle,
  };
  enum Actions {
    AnimComplete,
    TweenComplete,
    TimeElapsed,
    DestinationReached,
  };

protected:
  void onAnimationComplete(const std::string& name);
  void onTweenComplete(const std::string& name);

private:
  void startSpin();

  TextureBuffer normalMap;
  StateMachine<States, Actions, Diesper*> state;
  float waitTime;
  DieEntity* die;

  float targetZ;
};

#endif
