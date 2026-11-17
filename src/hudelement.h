#ifndef PIP_HUDELEMENT_H
#define PIP_HUDELEMENT_H

#include <string>
#include <vector>
#include "geometry.h"
#include "graphics.h"
#include "entity.h"
#include "nanovg/nanovg.h"

struct NVGcontext;

namespace Pip {
class MouseEvent;
}

class HUDElement : public Component<HUDElement>
{
public:
  HUDElement(Entity* entity, const Pip::RectF& rect = Pip::RectF(), HUDElement* parent = nullptr);
  virtual ~HUDElement();

  inline HUDElement* parent() const { return m_parent; }

  void add(HUDElement* child);
  void remove(HUDElement* child);
  inline std::vector<HUDElement*> children() const { return m_children; }

  Pip::RectF bounds;
  Pip::PointF windowOffset() const;
  Pip::RectF windowBounds() const;

  void render();

  virtual void mouseDownEvent(Pip::MouseEvent* event);
  virtual void mouseUpEvent(Pip::MouseEvent* event);

protected:
  virtual void onHUDRender() = 0;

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
};

#endif
