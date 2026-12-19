#include "hudelement.h"
#include "pipsystem.h"
#include "scene.h"
#include "nanovg/nanovg.h"
#include <algorithm>

HUDElement::HUDElement(std::function<void(Scene*)>&& renderCB, Entity* entity, const Pip::RectF& rect, HUDElement* parent)
: Component(entity), bounds(rect), ctx(nullptr), m_parent(parent), renderCB(std::move(renderCB))
{
  if (parent)
    parent->add(this);
}

HUDElement::~HUDElement()
{
  for (HUDElement* child : children()) {
    child->m_parent = m_parent;
  }
  if (m_parent)
    m_parent->remove(this);
}

void HUDElement::setParent(HUDElement* parent)
{
  // Note: deparenting the HUD element doesn't deparent its entity
  // This is intentional for lifecycle management
  if (m_parent)
    m_parent->remove(this);
  m_parent = parent;
  if (parent)
    parent->add(this);
}

void HUDElement::onStart(Scene* scene)
{
  for (HUDElement* child : m_children) {
    // might double-add but this is harmless
    scene->add(child->entity);
  }
}

void HUDElement::onUpdate(float)
{
  if (anchor == Anchor::None)
    return;

  Pip::RectF parentBounds;
  if (m_parent)
    parentBounds = m_parent->bounds;
  else if (entity && entity->scene())
    parentBounds = entity->scene()->screenRect();
  else
    parentBounds = Pip::RectF(0, 0, PIP->width(), PIP->height());

  switch (anchor & VerticalMask) {
    case Anchor::North:
    case Anchor::VFill:
      bounds.y = 0;
      break;
    case Anchor::VCenter:
      bounds.y = (parentBounds.height - bounds.height) / 2;
      break;
    case Anchor::South:
      bounds.y = parentBounds.height - bounds.height;
      break;
    default:
      break;
  }

  switch (anchor & HorizontalMask) {
    case Anchor::West:
    case Anchor::HFill:
      bounds.x = 0;
      break;
    case Anchor::HCenter:
      bounds.x = (parentBounds.width - bounds.width) / 2;
      break;
    case Anchor::East:
      bounds.x = parentBounds.width - bounds.width;
      break;
    default:
      break;
  }

  if (anchor & Anchor::HFill)
    bounds.width = parentBounds.width;
  if (anchor & Anchor::VFill)
    bounds.height = parentBounds.height;
}

void HUDElement::onHUDRender(Scene* scene)
{
  if (renderCB) {
    renderCB(scene);
  }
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

void HUDElement::render(Scene* scene)
{
  ctx = PIP->nvgContext();
  save();
  reset();

  onHUDRender(scene);

  restore();

  for (HUDElement* child : m_children)
    child->render(scene);
}

void HUDElement::save()
{
  nvgSave(ctx);
}

void HUDElement::reset()
{
  nvgReset(ctx);
}

void HUDElement::restore()
{
  nvgRestore(ctx);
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
  nvgTextAlign(PIP->nvgContext(), alignment);
}

void HUDElement::drawText(const std::string& text, const Pip::PointF& pos)
{
  nvgText(ctx, pos.x, pos.y, text.c_str(), nullptr);
}

void HUDElement::drawTextBox(const std::string& text, const Pip::RectF& rect)
{
  nvgTextBox(ctx, rect.x, rect.y, rect.width, text.c_str(), nullptr);
}
