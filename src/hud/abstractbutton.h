#ifndef PIP_ABSTRACTBUTTON_H
#define PIP_ABSTRACTBUTTON_H

#include "ecs/hudentity.h"
#include "delegate.h"
#include "mousebuttonlistener.h"

class AbstractButton : public HUDEntity, public MouseButtonListener
{
public:
  AbstractButton(const HUDParent& parent = nullptr);

  void onUpdate(float) override;
  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;

  Delegate<> onClicked, onReleased;

  inline bool isPressed() const { return isDown; }

private:
  bool isDown;
};

#endif
