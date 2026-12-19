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
  HUDElement(std::function<void(Scene*)>&& renderCB, Entity* entity, const Pip::RectF& rect = Pip::RectF(), HUDElement* parent = nullptr);

  template <typename T>
  static std::function<void(Scene*)> getRenderCB(T* entity)
  {
    if constexpr (!std::derived_from<T, HUDElement> && requires { entity->onHUDRender((Scene*)nullptr); })
      return [entity](Scene* scene){ entity->onHUDRender(scene); };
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
  : HUDElement(getRenderCB(entity), entity, rect, parent) {}

  virtual ~HUDElement();

  void onStart(Scene* scene) override;
  void onUpdate(float) override;
  virtual void onHUDRender(Scene* scene);

  inline HUDElement* parent() const { return m_parent; }
  // disambiguator for HUDEntity
  inline HUDElement* parentElement() const { return parent(); }
  virtual void setParent(HUDElement* parent);

  void add(HUDElement* child);
  void remove(HUDElement* child);
  inline std::vector<HUDElement*> children() const { return m_children; }

  int anchor = Anchor::None;
  Pip::RectF bounds;
  Pip::PointF windowOffset() const;
  Pip::RectF windowBounds() const;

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

private:
  NVGcontext* ctx;
  HUDElement* m_parent;
  std::vector<HUDElement*> m_children;
  std::function<void(Scene*)> renderCB;
};

#endif
