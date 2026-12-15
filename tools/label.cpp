#include "label.h"

Label::Label(const std::string& text, HUDElement* parent)
: HUDElement(this, {}, parent), font("NotoSans-Regular", 16), text(text)
{
  // initializers only
}

void Label::onHUDRender(Scene*)
{
  auto [x, y] = windowOffset();
  setStrokeStyle(nvgRGB(255, 255, 255));
  font.makeCurrent();
  setTextAlign(NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);
  drawTextBox(text, { x, y + bounds.height / 2 + 2, bounds.width, bounds.height / 2 - 2 });
}
