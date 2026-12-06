#ifndef PIP_DIEBASE_H
#define PIP_DIEBASE_H

#include "ecs/rig.h"
#include "ecs/meshrenderer.h"
#include "mesh.h"
#include <functional>

class DieRendererBase : public MeshRenderer
{
public:
  DieRendererBase(Entity* entity, Mesh* mesh);

  const Pip::MaterialSet* selectedMaterials;
  float glow;
  bool isSecond;
};

class DieBase : public Rig
{
public:
  DieBase(const std::string& rig);

  void start(Scene*) override;
  void update(float deltaTime) override;

  void roll(const Vector3& destPos);
  void recall();

  int value() const;

  void setRenderer(const std::function<DieRendererBase*(Entity*)>& factory);
  void setMaterials(const Pip::MaterialSet* mats);

protected:
  enum State {
    Idle,
    Rolling,
    Rolled,
    Recalling,
  };
  State state;

  void newSpin();
  void updateSpin(float deltaTime, float alpha, const Vector3& targetVec);
  virtual void reset();

  void setGlow(float level, bool isSecond = false);

  MeshRenderer* createMeshRenderer(Entity* bone, Mesh* mesh) override;

private:
  Vector3 origin;
  Vector3 angleVec;
  Vector3 targetVec;
  Vector3 localAxis;
  Vector3 jumpDest;

  float recallTime;
  float rollTime;
  int rollValue;

  std::map<Entity*, DieRendererBase*> renderers;
};

#endif
