#include "mousemovelistener.h"
#include "pipsystem.h"

namespace {
int listenerCount = 0;
}

MouseMoveListener::MouseMoveListener()
: m_containsMouse(false)
{
  if (listenerCount == 0)
    PIP->enableMouseTracking();
  ++listenerCount;
}

MouseMoveListener::~MouseMoveListener()
{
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
