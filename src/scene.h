#ifndef PIP_SCENE_H
#define PIP_SCENE_H

#include "entity.h"
#include "geometry.h"
#include "transform.h"
#include <ranges>
#include <vector>

class BoundShader;
class HUDElement;
class MeshRenderer;
class Renderer;

namespace detail {
template <typename COMPONENT>
using ComponentTransformView = std::ranges::transform_view<std::ranges::ref_view<const std::vector<Entity*>>, COMPONENT*(*)(Entity*)>;

template <typename COMPONENT>
using ComponentView = std::ranges::filter_view<ComponentTransformView<COMPONENT>, bool(*)(COMPONENT*)>;
}

class Scene
{
public:
  Scene();
  virtual ~Scene();

  Transform camera;
  Matrix4 cameraMatrix() const;
  void applyCamera(BoundShader* shader);

  Pip::Ray viewPointToRay(const Pip::PointF& pos) const;
  HUDElement* elementAt(const Pip::PointF& pos) const;
  MeshRenderer* meshAt(const Pip::PointF& pos) const;
  Entity* entityAt(const Pip::PointF& pos) const;

  void onResize(int viewWidth, int viewHeight);
  void updateCamera();

  std::span<Entity* const> entities() const;
  void add(Entity* entity);
  void remove(Entity* entity);

  template <typename COMPONENT>
  detail::ComponentView<COMPONENT> components() const
  {
    return sceneEntities |
      std::views::transform(+[](Entity* e) -> COMPONENT* { return e->component<COMPONENT>(); }) |
      std::views::filter(+[](COMPONENT* c) -> bool { return c; });
  }

  detail::ComponentView<HUDElement> hudElements() const;
  detail::ComponentView<Renderer> renderers() const;
  detail::ComponentView<MeshRenderer> meshRenderers(bool fromMouse = false) const;

private:
  std::vector<Entity*> sceneEntities;

  Matrix4 viewMatrix;
  Matrix4 projMatrix;
  Matrix4 vpMatrix;
};

#endif
