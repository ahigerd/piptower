#include "abstractbutton.h"

AbstractButton::AbstractButton(const HUDParent& parent)
: HUDEntity(parent), isDown(false)
{
  // initializers only
}

void AbstractButton::onUpdate(float)
{
  if (isDown && !isVisible()) {
    isDown = false;
    if (onReleased)
      onReleased();
  }
}

void AbstractButton::mouseDownEvent(Pip::MouseEvent*)
{
  isDown = true;
  if (onClicked)
    onClicked();
}

void AbstractButton::mouseUpEvent(Pip::MouseEvent*)
{
  isDown = false;
  if (onReleased)
    onReleased();
}
