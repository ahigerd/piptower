#include "rigbone.h"
#include "meshrenderer.h"
#include "rig.h"

RigBone::RigBone(Rig* parent, const std::string& submesh)
: name(submesh)
{
  setParent(parent);
}

Rig* RigBone::rig() const
{
  return static_cast<Rig*>(parent().get());
}

void RigBone::start(Scene* scene)
{
  Renderer* parentRenderer = rig()->component<Renderer>();
  meshRenderer.reset(nullptr);
  meshRenderer.reset(new MeshRenderer(this, rig()->data->mesh));
  meshRenderer->shader = parentRenderer->shader;
  meshRenderer->shadowShader = parentRenderer->shadowShader;
  meshRenderer->shapeName = name;
  meshRenderer->origin = rig()->data->bones[name].origin;
  meshRenderer->inheritUniforms(parentRenderer);
  /*
  MeshRenderer* mr = dynamic_cast<MeshRenderer*>(parentRenderer);
  if (mr) {
    meshRenderer->mouseIgnore = mr->mouseIgnore;
  }
  */
}
