#include "rigbone.h"
#include "meshrenderer.h"
#include "rig.h"

RigBone::RigBone(Rig* parent, const std::string& submesh)
: name(submesh)
{
  setParent(parent->entity);
}

Rig* RigBone::rig() const
{
  return parent()->component<Rig>();
}

void RigBone::onStart(Scene* scene)
{
  Renderer* parentRenderer = parent()->component<Renderer>();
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
