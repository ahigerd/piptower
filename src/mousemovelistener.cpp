#include "mousemovelistener.h"
#include "pipsystem.h"

namespace {
int listenerCount = 0;
int trackerCount = 0;
}

bool MouseMoveListener::isMouseTracking()
{
  return trackerCount > 0;
}

MouseMoveListener::MouseMoveListener(bool tracking)
: m_containsMouse(false), m_tracking(tracking)
{
  if (listenerCount == 0)
    PIP->enableMouseTracking();
  ++listenerCount;
  if (m_tracking) {
    ++trackerCount;
  }
}

MouseMoveListener::~MouseMoveListener()
{
  if (m_tracking) {
    --trackerCount;
  }
  --listenerCount;
  if (listenerCount == 0)
    PIP->disableMouseTracking();
  if (PIP->lastHover == this)
    PIP->lastHover = nullptr;
}

void MouseMoveListener::mouseMoveEvent(Pip::MouseEvent*)
{
  // default implementation does nothing
}

void MouseMoveListener::enterEvent(Pip::MouseEvent*)
{
  // default implementation does nothing
}

void MouseMoveListener::leaveEvent(Pip::MouseEvent*)
{
  // default implementation does nothing
}
