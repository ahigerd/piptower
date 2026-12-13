#ifndef PIP_DIEBASE_H
#define PIP_DIEBASE_H

#include "ecs/rig.h"
#include "ecs/meshrenderer.h"
#include "mesh.h"
#include "mousemovelistener.h"
#include "mousebuttonlistener.h"

class DieBase : public Entity, public MouseButtonListener, public MouseMoveListener
{
public:
  DieBase(const std::string& rig);

  void onStart(Scene* scene) override;
  void onUpdate(float deltaTime) override;

  void roll(const Vector3& destPos);
  void recall();

  int value() const;

  void setMaterials(const Pip::MaterialSet* mats);

protected:
  Rig rig;
  MeshRenderer meshRenderer;

  enum State {
    Idle,
    Rolling,
    Rolled,
    Recalling,
  };
  State rollState;

  void newSpin();
  void updateSpin(float deltaTime, float alpha, const Vector3& targetVec);
  void updateOutline(float deltaTime);
  virtual void reset();

  void setGlow(float level, bool isSecond = false);

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void enterEvent(Pip::MouseEvent* event) override;
  void leaveEvent(Pip::MouseEvent* event) override;

protected:
  bool hovered = false;
  bool selected = false;
  float outlineTime = 0;
  bool outlineDir = false;

private:
  Vector3 origin;
  Vector3 angleVec;
  Vector3 targetVec;
  Vector3 localAxis;
  Vector3 jumpDest;

  float recallTime;
  float rollTime;
  int rollValue;
};

#endif
