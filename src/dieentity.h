#ifndef PIP_DIEENTITY_H
#define PIP_DIEENTITY_H

#include "entity.h"
#include "mesh.h"
#include "mousebuttonlistener.h"

class MeshRenderer;

class DieEntity : public Entity, public MouseButtonListener
{
public:
  DieEntity();

  void update(float deltaTime) override;

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;

private:
  void newSpin();

  static Mesh mesh;
  MeshRenderer* mr;
  Vector3 origin;
  Vector3 angleVec;
  Vector3 targetVec;
  Vector3 localAxis;
  bool spin;
  float rollTime;
  int rollValue;
};

#endif
