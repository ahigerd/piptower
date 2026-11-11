#include "mousemovelistener.h"
#include "hudelement.h"
#include "pipsystem.h"

namespace {
int listenerCount = 0;
}

MouseMoveListener::MouseMoveListener(HUDElement* element)
: Component(element), element(element), m_containsMouse(false)
{
  if (listenerCount == 0)
    PipSystem::instance()->enableMouseTracking();
  ++listenerCount;
}

MouseMoveListener::~MouseMoveListener()
{
  --listenerCount;
  if (listenerCount == 0)
    PipSystem::instance()->disableMouseTracking();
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
