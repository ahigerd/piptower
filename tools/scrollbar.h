#ifndef PIP_SCROLLBAR_H
#define PIP_SCROLLBAR_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "mousebuttonlistener.h"
#include "mousemovelistener.h"
#include "textbutton.h"

class ScrollBar : public Entity, public HUDElement, public MouseButtonListener, public MouseMoveListener
{
public:
  ScrollBar(HUDElement* parent = nullptr);

  void setRange(float min, float max);
  void setValue(float v);
  float value() const { return m_value; }

  void onUpdate(float) override;
  void onHUDRender(Scene*);

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseMoveEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;

  std::function<void(float)> onChanged;

private:
  float gripWidth() const;
  void onDecrease();
  void onIncrease();

  TextButton decrease, increase;
  Pip::Path frame, grip;
  float oldW, oldH;
  float minValue, maxValue, m_value;
  float stepTimer;
  bool isDown;
};

#endif
