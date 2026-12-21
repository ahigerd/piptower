#ifndef PIP_GRAPHICS_H
#define PIP_GRAPHICS_H

#include <string>
#include "geometry.h"

struct NVGcontext;

namespace Pip {

class Font
{
public:
  Font(const std::string& name, float fontSize = 10.0f);
  Font(const Font&) = default;
  Font(Font&&) = default;

  Font& operator=(const Font&) = default;
  Font& operator=(Font&&) = default;

  float fontSize = 10.0f;
  float spacing = 0.0f;
  float lineHeight = 1.0f;

  void makeCurrent();

  Pip::RectF textBounds(const std::string& text) const;
  float textAdvance(const std::string& text) const;
  inline float textAdvance(char ch) const { return textAdvance(std::string(1, ch)); }

private:
  NVGcontext* ctx;
  int nvgHandle;
};

class HUDImage
{
public:
  explicit HUDImage(const std::string& path);
};

}

#endif
