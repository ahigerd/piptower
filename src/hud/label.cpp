#include "label.h"

Label::Label(const std::string& text, const HUDParent& parent)
: HUDEntity(parent), font("NotoSans-Regular", 16), text(text), color(nvgRGB(255, 255, 255))
{
  setBounds(font.textBounds(text));
}

void Label::onHUDRender(Scene*)
{
  auto [x, y, w, h] = windowBounds();
  setStrokeStyle(color);
  font.makeCurrent();
  setTextAlign(NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);
  drawTextBox(text, { x, y + h / 2 + 2, w, h / 2 - 2 });
}
