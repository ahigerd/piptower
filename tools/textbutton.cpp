#include "textbutton.h"

TextButton::TextButton(const std::string& label, const HUDParent& parent)
: AbstractButton(parent), label(label), font("NotoSans-Regular", 16), oldW(0), oldH(0)
{
  // initializers only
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
  if (isPressed()) {
    fill();
    setFillStyle(nvgRGB(0, 0, 0));
  } else {
    setFillStyle(nvgRGB(255, 255, 255));
  }
  font.makeCurrent();
  setTextAlign(NVG_ALIGN_CENTER | NVG_ALIGN_MIDDLE);
  drawTextBox(label, { x, y + bounds.height / 2 + 2, bounds.width, bounds.height / 2 - 2 });
}
