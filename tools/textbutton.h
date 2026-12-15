#ifndef PIP_TEXTBUTTON_H
#define PIP_TEXTBUTTON_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "mousebuttonlistener.h"

class TextButton : public Entity, public HUDElement, public MouseButtonListener
{
public:
  TextButton(const std::string& label, HUDElement* parent = nullptr);

  void onUpdate(float) override;
  void onHUDRender(Scene*);

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;

  std::function<void()> onClicked;
  std::function<void()> onReleased;

  inline bool isPressed() const { return isDown; }

private:
  std::string label;
  Pip::Font font;
  Pip::Path frame;
  float oldW, oldH;
  bool isDown;
};

#endif
