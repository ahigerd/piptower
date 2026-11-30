#ifndef PIP_DIEENTITY_H
#define PIP_DIEENTITY_H

#include "ecs/entity.h"
#include "ecs/mousebuttonlistener.h"
#include "mesh.h"

class DieRenderer;

class DieEntity : public Entity, public MouseButtonListener
{
public:
  DieEntity(int dieIndex);

  void start(Scene*) override;
  void update(float deltaTime) override;

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;
  void roll();
  void recall();

  int value() const;
  void setCombo(int power, int index, bool isSecond);

  void setMaterials(const Pip::MaterialSet* mats);

private:
  void newSpin();

  Vector3 origin;
  Vector3 angleVec;
  Vector3 targetVec;
  Vector3 localAxis;

  enum State {
    Idle,
    Rolling,
    Rolled,
    Recalling,
  };
  State state;

  int dieIndex;
  float recallTime;
  float rollTime;
  int rollValue;

  DieRenderer* renderer;
  float glowTime;
  int comboPower;
  int comboIndex;
  bool isSecondCombo;
};

#endif
