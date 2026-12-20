#include "label.h"

Label::Label(const std::string& text, const HUDParent& parent)
: HUDEntity(parent), font("NotoSans-Regular", 16), text(text), color(nvgRGB(255, 255, 255))
{
  // initializers only
}

void Label::onHUDRender(Scene*)
{
  auto [x, y] = windowOffset();
  setStrokeStyle(color);
  font.makeCurrent();
  setTextAlign(NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);
  drawTextBox(text, { x, y + bounds().height / 2 + 2, bounds().width, bounds().height / 2 - 2 });
}
