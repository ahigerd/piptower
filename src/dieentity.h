#ifndef PIP_DIEENTITY_H
#define PIP_DIEENTITY_H

#include "entity.h"
#include "mousebuttonlistener.h"

class DieRenderer;

class DieEntity : public Entity, public MouseButtonListener
{
public:
  DieEntity();

  void start() override;
  void update(float deltaTime) override;

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;

private:
  void newSpin();

  Vector3 origin;
  Vector3 angleVec;
  Vector3 targetVec;
  Vector3 localAxis;
  bool spin;
  float recallTime;
  float rollTime;
  int rollValue;

  DieRenderer* renderer;
  float glowTime;
};

#endif
