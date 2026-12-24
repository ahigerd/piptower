#include "frame.h"

Frame::Frame(const HUDParent& parent)
: Frame({}, parent)
{
  // forwarded constructor only
}

Frame::Frame(const Pip::RectF& bounds, const HUDParent& parent)
: HUDEntity(bounds, parent), strokeColor(nvgRGB(255, 255, 255)), fillColor(nvgRGB(0, 0, 0))
{
  // initializers only
}

void Frame::onBoundsChanged(const Pip::RectF& bounds)
{
  frame.clear();
  frame.rect({ 0, 0, bounds.width, bounds.height });
}

void Frame::onHUDRender(Scene*)
{
  save();
  setStrokeStyle(strokeColor);
  setFillStyle(fillColor);
  frame.apply(windowOffset());
  fill();
  stroke();
  restore();
}
