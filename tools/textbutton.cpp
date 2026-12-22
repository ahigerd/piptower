#include "textbutton.h"

TextButton::TextButton(const std::string& label, const HUDParent& parent)
: AbstractButton(parent), isLockedDown(false), font("NotoSans-Regular", 16), label(label)
{
  // initializers only
}

void TextButton::onBoundsChanged(const Pip::RectF& bounds)
{
  if (!bounds.width || !bounds.height) {
    Pip::RectF b = font.textBounds(label);
    resize(b.width + 8, b.height + 4);
  }
  frame.clear();
  frame.rect({ 0, 0, bounds.width, bounds.height });
}

void TextButton::onHUDRender(Scene*)
{
  auto [x, y, w, h] = windowBounds();
  setStrokeStyle(nvgRGB(255, 255, 255));
  frame.apply({ x, y });
  stroke();
  if (isPressed() || isLockedDown) {
    fill();
    setFillStyle(nvgRGB(0, 0, 0));
  } else {
    setFillStyle(nvgRGB(255, 255, 255));
  }
  font.makeCurrent();
  setTextAlign((alignLeft ? NVG_ALIGN_LEFT : NVG_ALIGN_CENTER) | NVG_ALIGN_MIDDLE);
  drawTextBox(label, { x + 2, y + h / 2 + 2, w - 4, h / 2 - 2 });
}
