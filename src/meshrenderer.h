#ifndef PIP_MESHRENDERER_H
#define PIP_MESHRENDERER_H

#include "renderer.h"
#include "geometry.h"
#include <memory>

class BoundShader;
class GLShader;
class Mesh;
class Scene;

class MeshRenderer : public Renderer
{
public:
  MeshRenderer(Entity* entity, Mesh* mesh = nullptr);
  MeshRenderer(Entity* entity, const std::string& path);

  void setShader(GLShader* shader);

  Pip::AABB aabb() const;
  Pip::RectF screenRect() const;
  float raycastAABB(const Pip::Ray& ray) const;

  Mesh* mesh;
  std::unique_ptr<BoundShader> shader;
  bool mouseIgnore;

protected:
  void onRender(Scene* scene) override;
};

#endif
