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
  void update(float deltaTime) override;

  enum States {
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

  float outlineTime = 0;
  bool outlineDir = false;
};

#endif
