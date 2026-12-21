#include "graphics.h"
#include "nanovg/nanovg.h"
#include "pipsystem.h"

namespace Pip {

Font::Font(const std::string& name, float fontSize)
: fontSize(fontSize), ctx(PIP->nvgContext()), nvgHandle(-1)
{
  nvgHandle = nvgFindFont(ctx, name.c_str());
  if (nvgHandle < 0) {
    nvgHandle = nvgCreateFont(ctx, name.c_str(), ("res/" + name + ".ttf").c_str());
  }
}

void Font::makeCurrent()
{
  nvgFontFaceId(ctx, nvgHandle);
  nvgFontSize(ctx, fontSize);
  nvgTextLetterSpacing(ctx, spacing);
  nvgTextLineHeight(ctx, lineHeight);
}

Pip::RectF Font::textBounds(const std::string& text) const
{
  Pip::RectF bounds;
  nvgSave(ctx);

  nvgTextBounds(ctx, 0, 0, text.c_str(), nullptr, bounds.bounds);
  bounds.width -= bounds.x;
  bounds.height -= bounds.y;

  nvgRestore(ctx);
  return bounds;
}

float Font::textAdvance(const std::string& text) const
{
  nvgSave(ctx);
  float advance = nvgTextBounds(ctx, 0, 0, text.c_str(), nullptr, nullptr);
  nvgRestore(ctx);
  return advance;
}

}
