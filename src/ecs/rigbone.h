#ifndef PIP_RIGBONE_H
#define PIP_RIGBONE_H

#include "entity.h"
#include <memory>

class MeshRenderer;
class Rig;

class RigBone : public Entity
{
public:
  RigBone(Rig* parent, const std::string& submesh);

  void onStart(Scene* scene) override;

  std::unique_ptr<MeshRenderer> meshRenderer;
  const std::string name;

private:
  Rig* rig() const;
};

#endif
