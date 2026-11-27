#include "mousebuttonlistener.h"

#include "hudelement.h"
#include "pipsystem.h"

namespace {
int listenerCount = 0;
}

MouseButtonListener::MouseButtonListener(Entity* entity)
: Component(entity), m_containsMouse(false)
{
  // initializers only
}

MouseButtonListener::~MouseButtonListener()
{
  // no-op
}

void MouseButtonListener::mouseDownEvent(Pip::MouseEvent* event)
{
  // default implementation does nothing
}

void MouseButtonListener::mouseUpEvent(Pip::MouseEvent* event)
{
  // default implementation does nothing
}
