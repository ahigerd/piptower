#include "hudelement.h"
#include "keyboardlistener.h"
#include "mousemovelistener.h"
#include "pipsystem.h"
#include "scene.h"
#include "nanovg/nanovg.h"
#include <algorithm>

HUDElement::HUDElement(HUDElement::RenderCB&& renderCB, HUDElement::BoundsCB&& boundsCB, HUDElement::BoundsCB&& childBoundsCB, Entity* entity, const Pip::RectF& rect, HUDElement* parent)
: Component(entity), ctx(nullptr), m_parent(parent), renderCB(std::move(renderCB)), boundsCB(std::move(boundsCB)), childBoundsCB(std::move(childBoundsCB)), m_bounds(rect), m_boundsDirty(true), m_visible(true)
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
  updateGeometry();
}

bool HUDElement::hasParent(HUDElement* parent) const
{
  const HUDElement* e = this;
  do {
    if (e == parent)
      return true;
    e = e->m_parent;
  } while (e);
  return false;
}

void HUDElement::onStart(Scene* scene)
{
  for (HUDElement* child : m_children) {
    // might double-add but this is harmless
    scene->add(child->entity);
  }
  updateGeometry(true);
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

void HUDElement::setAnchor(int anchor)
{
  if (anchor != m_anchor) {
    m_anchor = anchor;
    m_boundsDirty = true;
  }
}

const Pip::RectF& HUDElement::bounds() const
{
  return m_bounds;
}

const Pip::RectF& HUDElement::bounds()
{
  if (m_boundsDirty) {
    updateGeometry();
  }
  return m_bounds;
}

void HUDElement::setBounds(const Pip::RectF& bounds)
{
  if (bounds != m_bounds) {
    m_bounds = bounds;
    m_boundsDirty = true;
  }
}

void HUDElement::move(float x, float y)
{
  if (m_anchor != None) {
    std::cerr << "[WARN] Attempting to move anchored HUD element" << std::endl;
    return;
  }
  if (x != m_bounds.x || y != m_bounds.y) {
    m_bounds.x = x;
    m_bounds.y = y;
    m_boundsDirty = true;
  }
}

void HUDElement::resize(float width, float height)
{
  if (width != m_bounds.width || height != m_bounds.height) {
    m_bounds.width = width;
    m_bounds.height = height;
    m_boundsDirty = true;
  }
}

void HUDElement::onBoundsChanged(const Pip::RectF& bounds)
{
  if (boundsCB)
    boundsCB(bounds);
}

void HUDElement::onChildBoundsChanged(const Pip::RectF& bounds)
{
  if (childBoundsCB)
    childBoundsCB(bounds);
}

void HUDElement::updateGeometry(bool force)
{
  m_boundsDirty = m_boundsDirty || force;
  while (m_boundsDirty) {
    m_boundsDirty = false;
    if (m_anchor != None) {
      Pip::RectF parentBounds;
      if (m_parent)
        parentBounds = m_parent->m_bounds;
      else if (entity && entity->scene())
        parentBounds = entity->scene()->screenRect();
      else
        parentBounds = Pip::RectF(0, 0, PIP->width(), PIP->height());

      switch (m_anchor & VerticalMask) {
        case Anchor::North:
        case Anchor::VFill:
          m_bounds.y = 0;
          break;
        case Anchor::VCenter:
          m_bounds.y = (parentBounds.height - m_bounds.height) / 2;
          break;
        case Anchor::South:
          m_bounds.y = parentBounds.height - m_bounds.height;
          break;
        default:
          break;
      }

      switch (m_anchor & HorizontalMask) {
        case Anchor::West:
        case Anchor::HFill:
          m_bounds.x = 0;
          break;
        case Anchor::HCenter:
          m_bounds.x = (parentBounds.width - m_bounds.width) / 2;
          break;
        case Anchor::East:
          m_bounds.x = parentBounds.width - m_bounds.width;
          break;
        default:
          break;
      }

      if (m_anchor & Anchor::HFill)
        m_bounds.width = parentBounds.width;
      if (m_anchor & Anchor::VFill)
        m_bounds.height = parentBounds.height;
    }

    m_windowBounds = m_bounds;
    HUDElement* e = parent();
    while (e) {
      m_windowBounds.x += e->m_bounds.x;
      m_windowBounds.y += e->m_bounds.y;
      e = e->parent();
    }

    onBoundsChanged(m_bounds);

    e = parent();
    while (e) {
      e->onChildBoundsChanged(e->m_bounds);
      e = e->parent();
    }
  }

  for (HUDElement* child : m_children) {
    child->updateGeometry(true);
  }
}

Pip::PointF HUDElement::windowOffset() const
{
  return { m_windowBounds.x, m_windowBounds.y };
}

Pip::RectF HUDElement::windowBounds() const
{
  if (m_boundsDirty) {
    Pip::RectF b = m_bounds;
    HUDElement* e = parent();
    while (e) {
      b.x += e->m_bounds.x;
      b.y += e->m_bounds.y;
      e = e->parent();
    }
    return b;
  }
  return m_windowBounds;
}

const Pip::RectF& HUDElement::windowBounds()
{
  if (m_boundsDirty) {
    updateGeometry();
  }
  return m_windowBounds;
}

bool HUDElement::isVisible() const
{
  if (!m_visible)
    return false;
  if (m_parent)
    return m_parent->isVisible();
  return true;
}

void HUDElement::setVisible(bool on)
{
  m_visible = on;
  if (!on) {
    onHidden();
  }
}

void HUDElement::onHidden()
{
  KeyboardListener* k = dynamic_cast<KeyboardListener*>(entity);
  if (k)
    PIP->releaseKeyboard(k);
  PIP->releaseModal(this);
  if (PIP->mouseGrabber == entity)
    PIP->mouseGrabber.reset();

  for (HUDElement* child : m_children)
    child->onHidden();
}

void HUDElement::render(Scene* scene)
{
  if (!isVisible())
    return;

  ctx = PIP->nvgContext();
  save();
  reset();

  onHUDRender(scene);

  restore();

  for (HUDElement* child : m_children) {
    child->render(scene);
  }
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
