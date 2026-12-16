#include "textbutton.h"

TextButton::TextButton(const std::string& label, HUDElement* parent)
: HUDElement(this, {}, parent), label(label), font("NotoSans-Regular", 16), oldW(0), oldH(0), isDown(false)
{
  if (parent)
    setParent(parent->entity);
}

void TextButton::onUpdate(float)
{
  if (oldW != bounds.width || oldH != bounds.height) {
    oldW = bounds.width;
    oldH = bounds.height;
    frame.clear();
    frame.rect({ 0, 0, bounds.width, bounds.height });
  }
}

void TextButton::onHUDRender(Scene*)
{
  auto [x, y] = windowOffset();
  setStrokeStyle(nvgRGB(255, 255, 255));
  frame.apply({ x, y });
  stroke();
  if (isDown) {
    fill();
    setFillStyle(nvgRGB(0, 0, 0));
  } else {
    setFillStyle(nvgRGB(255, 255, 255));
  }
  font.makeCurrent();
  setTextAlign(NVG_ALIGN_CENTER | NVG_ALIGN_MIDDLE);
  drawTextBox(label, { x, y + bounds.height / 2 + 2, bounds.width, bounds.height / 2 - 2 });
}

void TextButton::mouseDownEvent(Pip::MouseEvent*)
{
  isDown = true;
  if (onClicked)
    onClicked();
}

void TextButton::mouseUpEvent(Pip::MouseEvent*)
{
  isDown = false;
  if (onReleased)
    onReleased();
}
