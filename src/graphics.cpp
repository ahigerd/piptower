#include "graphics.h"
#include "nanovg/nanovg.h"
#include "pipsystem.h"

namespace Pip {

Font::Font(const std::string& name, float fontSize)
: fontSize(fontSize), ctx(PipSystem::instance()->nvgContext()), nvgHandle(-1)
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

}
