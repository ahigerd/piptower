#include "scrollbar.h"
#include "event.h"

ScrollBar::ScrollBar(HUDElement* parent)
: HUDElement(this, {}, parent), MouseMoveListener(false), decrease("<", this), increase(">", this), oldW(0), oldH(0),
  minValue(0), maxValue(100), m_value(0), stepTimer(0), isDown(false)
{
  setParent(parent->entity);
  decrease.onClicked = [this]{ onDecrease(); };
  increase.onClicked = [this]{ onIncrease(); };
}

float ScrollBar::gripWidth() const
{
  float h2 = bounds.height * 2;
  float w = bounds.width - h2;
  float gw = w / (maxValue - minValue);
  if (gw < 4)
    gw = 4;
  if (gw < h2)
    gw = h2;
  if (gw * 2 > w)
    gw = w / 2;
  return gw;
}

void ScrollBar::setValue(float v)
{
  if (v < minValue)
    v = minValue;
  else if (v > maxValue)
    v = maxValue;
  m_value = v;
  if (onChanged)
    onChanged(m_value);
}

void ScrollBar::setRange(float min, float max)
{
  if (min != minValue || max != maxValue) {
    minValue = min;
    maxValue = max;
    grip.clear();
    grip.rect({ bounds.height, 0, gripWidth(), bounds.height });
    setValue(m_value);
  }
}

void ScrollBar::onUpdate(float deltaTime)
{
  if (oldW != bounds.width || oldH != bounds.height) {
    oldW = bounds.width;
    oldH = bounds.height;
    decrease.bounds.width = bounds.height;
    decrease.bounds.height = bounds.height;
    increase.bounds.width = bounds.height;
    increase.bounds.height = bounds.height;
    increase.bounds.x = bounds.width - increase.bounds.width;
    setRange(minValue, maxValue);
    frame.clear();
    frame.rect({ 0, 0, bounds.width, bounds.height });
  }
  if (stepTimer > 0) {
    stepTimer -= deltaTime;
    if (stepTimer < 0) {
      if (decrease.isPressed()) {
        setValue(m_value - 1);
      } else if (increase.isPressed()) {
        setValue(m_value + 1);
      } else {
        return;
      }
      stepTimer = .125f;
    }
  }
}

void ScrollBar::onHUDRender(Scene*)
{
  auto [x, y] = windowOffset();
  setStrokeStyle(nvgRGB(255, 255, 255));
  frame.apply({ x, y });
  stroke();
  if (maxValue <= minValue)
    return;

  float v = (m_value - minValue) / (maxValue - minValue);
  v *= bounds.width - 2 * bounds.height - gripWidth();
  grip.apply({ x + v, y });
  stroke();
  if (isDown) {
    setFillStyle(nvgRGB(255, 255, 255));
    fill();
  }
}

void ScrollBar::onDecrease()
{
  setValue(m_value - 1);
  stepTimer = .5f;
}

void ScrollBar::onIncrease()
{
  setValue(m_value + 1);
  stepTimer = .5f;
}

void ScrollBar::mouseDownEvent(Pip::MouseEvent* event)
{
  isDown = true;
  float x = event->pos.x - decrease.bounds.width - windowOffset().x - gripWidth() * .5f;
  float w = bounds.width - decrease.bounds.width * 2 - gripWidth();
  setValue(x / w * (maxValue - minValue) + minValue);
}

void ScrollBar::mouseMoveEvent(Pip::MouseEvent* event)
{
  if (isDown) {
    mouseDownEvent(event);
  }
}

void ScrollBar::mouseUpEvent(Pip::MouseEvent*)
{
  isDown = false;
}
