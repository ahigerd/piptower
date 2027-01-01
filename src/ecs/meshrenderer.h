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

  void onStart(Scene*) override;

  Pip::AABB aabb() const;
  Pip::AABB tightAABB() const;
  Pip::RectF screenRect() const override;
  float raycastAABB(const Pip::Ray& ray) const;
  Pip::Ray::Hit raycast(const Pip::Ray& ray) const;

  Mesh* mesh;
  std::string shapeName; // empty: render all
  bool mouseIgnore = true; // invisible to mouse-based raycasts
  bool isBackground = false; // visible to shadow-depth raycasts
  float outlineWidth = 0;

  bool isOutlined() const override;
  void setOutline(float width, const Vector4& color = Vector4({{ 0, 0, 0, -1 }}));

  const Pip::MaterialSet* getMaterials() const;
  const Pip::MaterialSet* selectedMaterials;

  GLBuffer<Matrix4> instanceModels;
  GLBuffer<Matrix3> instanceNorms;

protected:
  void onRender(Scene* scene, GLShader* shader) override;
  void onRenderOutline(Scene* scene, GLShader* shader) override;
};

#endif
