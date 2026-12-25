#ifndef PIP_HUDELEMENT_H
#define PIP_HUDELEMENT_H

#include <concepts>
#include <functional>
#include <string>
#include <vector>
#include "entity.h"
#include "geometry.h"
#include "graphics.h"
#include "path.h"
#include "nanovg/nanovg.h"

class Scene;
struct NVGcontext;

namespace Pip {
class MouseEvent;
}

class HUDElement : public Component<HUDElement>
{
private:
  using RenderCB = std::function<void(Scene*)>;
  using BoundsCB = std::function<void(const Pip::RectF&)>;
  HUDElement(RenderCB&& renderCB, BoundsCB&& boundsCB, BoundsCB&& childBoundsCB, Entity* entity, const Pip::RectF& rect = Pip::RectF(), HUDElement* parent = nullptr);

  template <typename T>
  static RenderCB getRenderCB(T* entity)
  {
    if constexpr (!std::derived_from<T, HUDElement> && requires { entity->onHUDRender((Scene*)nullptr); })
      return [entity](Scene* scene){ entity->onHUDRender(scene); };
    return {};
  }

  template <typename T>
  static BoundsCB getBoundsCB(T* entity)
  {
    if constexpr (!std::derived_from<T, HUDElement> && requires { entity->onBoundsChanged(Pip::RectF()); })
      return [entity](const Pip::RectF& bounds){ entity->onBoundsChanged(bounds); };
    return {};
  }

  template <typename T>
  static BoundsCB getChildBoundsCB(T* entity)
  {
    if constexpr (!std::derived_from<T, HUDElement> && requires { entity->onChildBoundsChanged(Pip::RectF()); })
      return [entity](const Pip::RectF& bounds){ entity->onChildBoundsChanged(bounds); };
    return {};
  }

public:
  enum Anchor {
    None = 0,
    North = 1,
    South = 2,
    VFill = 4,
    VCenter = North | South,
    West = 8,
    East = 16,
    HFill = 32,
    HCenter = West | East,
    Center = VCenter | HCenter,
    Northwest = North | West,
    Northeast = North | East,
    Southwest = South | West,
    Southeast = South | East,
    Fill = VFill | HFill,
  };

  enum AnchorMask {
    VerticalMask = Anchor::VCenter | Anchor::VFill,
    HorizontalMask = Anchor::HCenter | Anchor::HFill,
  };

  template <typename T>
  requires std::derived_from<T, Entity>
  HUDElement(T* entity, const Pip::RectF& rect = Pip::RectF(), HUDElement* parent = nullptr)
  : HUDElement(getRenderCB(entity), getBoundsCB(entity), getChildBoundsCB(entity), entity, rect, parent) {}

  virtual ~HUDElement();

  void onStart(Scene* scene) override;
  virtual void onHUDRender(Scene* scene);

  inline HUDElement* parent() const { return m_parent; }
  // disambiguator for HUDEntity
  inline HUDElement* parentElement() const { return parent(); }
  virtual void setParent(HUDElement* parent);
  bool hasParent(HUDElement* parent) const;

  void add(HUDElement* child);
  void remove(HUDElement* child);
  inline const std::vector<HUDElement*>& children() const { return m_children; }

  inline int anchor() const { return m_anchor; }
  void setAnchor(int anchor);

  const Pip::RectF& bounds() const;
  const Pip::RectF& bounds();
  void setBounds(const Pip::RectF& bounds);
  void move(float x, float y);
  void resize(float width, float height);
  virtual void onBoundsChanged(const Pip::RectF& bounds);
  virtual void onChildBoundsChanged(const Pip::RectF& bounds);

  Pip::PointF windowOffset() const;
  Pip::RectF windowBounds() const;
  const Pip::RectF& windowBounds();

  void render(Scene*);

  void save();
  void reset();
  void restore();

  void setStrokeWidth(float width);
  void setStrokeStyle(const NVGcolor& color);
  void setStrokeStyle(const NVGpaint& style);
  void setFillStyle(const NVGcolor& color);
  void setFillStyle(const NVGpaint& style);
  // TODO: setTextBlur if I ever use it

  void applyPath(const Pip::Path& path, const Pip::PointF& pos);
  void stroke();
  void fill();

  void setTextAlign(int alignment);
  void drawText(const std::string& text, const Pip::PointF& pos);
  void drawTextBox(const std::string& text, const Pip::RectF& rect);

  bool isVisible() const;
  void setVisible(bool on);

  void updateGeometry(bool force = false);

private:
  friend class Scene;

  void onHidden();

  NVGcontext* ctx;
  HUDElement* m_parent;
  std::vector<HUDElement*> m_children;
  RenderCB renderCB;
  BoundsCB boundsCB;
  BoundsCB childBoundsCB;

  int m_anchor = Anchor::None;
  Pip::RectF m_bounds;
  Pip::RectF m_windowBounds;
  bool m_boundsDirty;
  bool m_visible;
};

#endif
