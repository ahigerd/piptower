#include "event.h"

static double lastMouseX = 0;
static double lastMouseY = 0;
static int lastMouseButtons = 0;
static int lastModifiers = 0;

namespace Pip {

Event::Event(Event::Type type)
: type(type)
{
  // initializers only
}

Event::~Event()
{
  // no-op
}

MouseEvent::MouseEvent(Event::Type type, double x, double y)
: Event(type), pos(x, y), button(0), buttons(lastMouseButtons), modifiers(lastModifiers)
{
  lastMouseX = x;
  lastMouseY = y;
}

MouseEvent::MouseEvent(Event::Type type, int button, int modifiers)
: Event(type), pos(lastMouseX, lastMouseY), button(1 << button), modifiers(modifiers)
{
  if (type == Event::MouseDown)
    lastMouseButtons |= this->button;
  else if (type == Event::MouseUp)
    lastMouseButtons &= ~(this->button);

  buttons = lastMouseButtons;
  lastModifiers = modifiers;
}

KeyEvent::KeyEvent(Event::Type type, int key, int scancode, int modifiers)
: Event(type), key(key), scancode(scancode), modifiers(modifiers)
{
  // initializers only
}

}
