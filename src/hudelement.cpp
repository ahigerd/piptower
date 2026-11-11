#include "hudelement.h"
#include "pipsystem.h"
#include "nanovg/nanovg.h"
#include <algorithm>

HUDElement::HUDElement(const Pip::RectF& rect, HUDElement* parent)
: bounds(rect), ctx(nullptr), m_parent(parent)
{
  if (parent)
    parent->add(this);
}

HUDElement::~HUDElement()
{
  if (m_parent)
    m_parent->remove(this);

  PipSystem::instance()->remove(this);
}

void HUDElement::add(HUDElement* child)
{
  m_children.push_back(child);
}

void HUDElement::remove(HUDElement* child)
{
  auto iter = std::find(m_children.begin(), m_children.end(), child);
  if (iter != m_children.end())
    m_children.erase(iter);
}

Pip::PointF HUDElement::windowOffset() const
{
  const HUDElement* e = this;
  Pip::PointF offset(0, 0);
  while (e) {
    offset.x += e->bounds.x;
    offset.y += e->bounds.y;
    e = e->parent();
  }
  return offset;
}

Pip::RectF HUDElement::windowBounds() const
{
  Pip::PointF offset = windowOffset();
  return Pip::RectF(offset.x, offset.y, bounds.width, bounds.height);
}

void HUDElement::render()
{
  ctx = PipSystem::instance()->nvgContext();
  nvgSave(ctx);
  nvgReset(ctx);

  onRender();

  nvgRestore(ctx);

  for (HUDElement* child : m_children)
    child->render();
}

void HUDElement::mouseDownEvent(Pip::MouseEvent* event)
{
  // default implementation does nothing
}

void HUDElement::mouseUpEvent(Pip::MouseEvent* event)
{
  // default implementation does nothing
}

void HUDElement::onRender()
{
  // default implementation does nothing
}

void HUDElement::setStrokeWidth(float width)
{
  nvgStrokeWidth(ctx, width);
}

void HUDElement::setStrokeStyle(const NVGcolor& color)
{
  nvgStrokeColor(ctx, color);
}

void HUDElement::setStrokeStyle(const NVGpaint& style)
{
  nvgStrokePaint(ctx, style);
}

void HUDElement::setFillStyle(const NVGcolor& color)
{
  nvgFillColor(ctx, color);
}

void HUDElement::setFillStyle(const NVGpaint& style)
{
  nvgFillPaint(ctx, style);
}

void HUDElement::applyPath(const Pip::Path& path, const Pip::PointF& pos)
{
  path.apply(pos);
}

void HUDElement::stroke()
{
  nvgStroke(ctx);
}

void HUDElement::fill()
{
  nvgFill(ctx);
}

void HUDElement::setTextAlign(int alignment)
{
  nvgTextAlign(PipSystem::instance()->nvgContext(), alignment);
}

void HUDElement::drawText(const std::string& text, const Pip::PointF& pos)
{
  nvgText(ctx, pos.x, pos.y, text.c_str(), nullptr);
}

void HUDElement::drawTextBox(const std::string& text, const Pip::RectF& rect)
{
  nvgTextBox(ctx, rect.x, rect.y, rect.width, text.c_str(), nullptr);
}
