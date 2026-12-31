#ifndef PIP_SCENE_H
#define PIP_SCENE_H

#include "geometry.h"
#include "transform.h"
#include "ecs/entity.h"
#include <functional>
#include <ranges>
#include <vector>

class GLShader;
class HUDElement;
class MeshRenderer;
class Renderer;

namespace detail {
template <typename COMPONENT>
using ComponentTransformView = std::ranges::transform_view<std::ranges::ref_view<const std::vector<Entity::Handle>>, COMPONENT*(*)(const Entity::Handle&)>;

template <typename COMPONENT>
using ComponentView = std::ranges::filter_view<ComponentTransformView<COMPONENT>, bool(*)(COMPONENT*)>;

template <typename COMPONENT>
using ComponentViewFunc = std::ranges::filter_view<ComponentTransformView<COMPONENT>, std::function<bool(COMPONENT*)>>;
}

class Scene
{
public:
  Scene();
  virtual ~Scene();

  Transform camera;
  Matrix4 cameraMatrix() const;
  void applyCamera(GLShader* shader);

  Vector3 lightDirection;
  Matrix4 lightMatrix;

  Pip::PointF viewPointToScreen(const Pip::PointF& pos) const;
  Pip::PointF screenPointToView(const Pip::PointF& pos) const;
  Pip::PointF worldPointToView(const Vector3& pos) const;
  Pip::PointF worldPointToScreen(const Vector3& pos) const;
  Pip::Ray screenPointToRay(const Pip::PointF& pos) const;
  Pip::Ray viewPointToRay(const Pip::PointF& pos) const;
  HUDElement* elementAt(const Pip::PointF& screenPos) const;
  MeshRenderer* meshAt(const Pip::PointF& pos) const;
  Entity* entityAt(const Pip::PointF& pos) const;

  const Pip::RectF& viewRect() const { return view; }
  const Pip::RectF& screenRect() const { return screen; }
  void setViewRect(const Pip::RectF& screenRect);
  void setViewScale(float size);
  inline float viewScale() const { return cameraSize; }

  void update(float deltaTime);
  void updateCamera();
  void render();
  void renderHUD();

  std::span<const Entity::Handle> entities() const;
  void add(Entity* entity);
  void remove(Entity* entity);

  template <typename COMPONENT>
  detail::ComponentView<COMPONENT> components() const
  {
    return sceneEntities |
      std::views::transform(+[](const Entity::Handle& e) -> COMPONENT* { return e ? e->component<COMPONENT>() : nullptr; }) |
      std::views::filter(+[](COMPONENT* c) -> bool { return c; });
  }

  detail::ComponentView<HUDElement> hudElements() const;
  detail::ComponentView<Renderer> renderers() const;
  detail::ComponentViewFunc<MeshRenderer> meshRenderers(bool fromMouse = false) const;

protected:
  virtual Matrix4 cameraMatrix(float nearWidth, float nearHeight) const;

private:
  void updateView(int w, int h, float size);
  bool isRemoving(Entity* entity) const;

  std::vector<Entity::Handle> sceneEntities;
  std::vector<Entity::Handle> startingEntities;
  std::vector<Entity::Handle> removingEntities;

  Pip::RectF screen;
  Pip::RectF view;
  Matrix4 viewMatrix;
  Matrix4 projMatrix;
  Matrix4 vpMatrix;
  Vector3 viewDir;

  void initShadow();
  std::uint32_t shadowFBO;
  std::uint32_t shadowTex;

  void initOutline();
  std::uint32_t outlineFBO;
  std::uint32_t outlineTex;

  float cameraSize;
};

#endif
