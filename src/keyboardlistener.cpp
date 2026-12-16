#include "keyboardlistener.h"
#include "pipsystem.h"

KeyboardListener::KeyboardListener()
{
  // initializers only
}

KeyboardListener::~KeyboardListener()
{
  if (!PipSystem::isShuttingDown())
    PIP->releaseKeyboard(this);
}

void KeyboardListener::keyPressEvent(Pip::KeyEvent* event)
{
  // default implementation does nothing
}

void KeyboardListener::keyReleaseEvent(Pip::KeyEvent* event)
{
  // default implementation does nothing
}

void KeyboardListener::typeEvent(Pip::KeyEvent* event)
{
  // default implementation does nothing
}
