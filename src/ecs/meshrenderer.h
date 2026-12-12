#ifndef PIP_MESHRENDERER_H
#define PIP_MESHRENDERER_H

#include "renderer.h"
#include "geometry.h"
#include "mesh.h"

class Scene;

class MeshRenderer : public Renderer
{
public:
  MeshRenderer(Entity* entity, Mesh* mesh = nullptr);
  MeshRenderer(Entity* entity, const std::string& path);

  Pip::AABB aabb() const;
  Pip::AABB tightAABB() const;
  virtual Pip::RectF screenRect() const;
  float raycastAABB(const Pip::Ray& ray) const;

  Mesh* mesh;
  std::string shapeName; // empty: render all
  bool mouseIgnore = true; // invisible to mouse-based raycasts
  bool isBackground = false; // visible to shadow-depth raycasts
  float outlineWidth = 0;

  bool isOutlined() const override;

  const Pip::MaterialSet* getMaterials() const;
  const Pip::MaterialSet* selectedMaterials;

protected:
  void onRender(Scene* scene, BoundShader* shader) override;
  void onRenderOutline(Scene* scene, BoundShader* shader) override;
};

#endif
