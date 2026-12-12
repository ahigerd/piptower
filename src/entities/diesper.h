#ifndef PIP_DIESPER_H
#define PIP_DIESPER_H

#include "diebase.h"
#include "statemachine.h"

struct DiesperActions;
class DieEntity;

class Diesper : public DieBase
{
  friend struct DiesperActions;
public:
  Diesper();

  void start(Scene* scene) override;
  void onUpdate(float deltaTime) override;

  enum States {
    Start,
    Idle,
    Waiting,
    Unfold,
    UnfoldWait,
    Walking,
    Fold,
    Spinning,
    Stopped,
  };
  enum Actions {
    AnimComplete,
    TimeElapsed,
    DestinationReached,
  };

protected:
  MeshRenderer* createMeshRenderer(Entity* bone, Mesh* mesh) override;
  void onAnimationComplete(const std::string& name) override;

private:
  void startSpin();

  StateMachine<States, Actions, Diesper*> state;
  float waitTime;
  DieEntity* die;
  Scene* scene;

  float targetZ;
};

#endif
