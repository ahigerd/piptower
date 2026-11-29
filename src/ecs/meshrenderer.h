#ifndef PIP_MESHRENDERER_H
#define PIP_MESHRENDERER_H

#include "renderer.h"
#include "geometry.h"

class Mesh;
class Scene;

class MeshRenderer : public Renderer
{
public:
  MeshRenderer(Entity* entity, Mesh* mesh = nullptr);
  MeshRenderer(Entity* entity, const std::string& path);

  Pip::AABB aabb() const;
  Pip::AABB tightAABB() const;
  Pip::RectF screenRect() const;
  float raycastAABB(const Pip::Ray& ray) const;

  Mesh* mesh;
  std::string shapeName; // empty: render all
  bool mouseIgnore; // invisible to mouse-based raycasts
  bool isBackground; // visible to shadow-depth raycasts

protected:
  void onRender(Scene* scene, BoundShader* shader) override;
};

#endif
