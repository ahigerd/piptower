#ifndef PIP_DIESPER_H
#define PIP_DIESPER_H

#include "ecs/rig.h"

class Diesper : public Rig
{
public:
  Diesper();

  void start(Scene* scene) override;
  void update(float deltaTime) override;

private:
  float totalTime;
  bool unfolded;
};

#endif
