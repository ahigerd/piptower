#ifndef PIP_TEXTBUTTON_H
#define PIP_TEXTBUTTON_H

#include "hud/abstractbutton.h"

class TextButton : public AbstractButton
{
public:
  TextButton(const std::string& label, const HUDParent& parent = nullptr);

  void onBoundsChanged(const Pip::RectF& bounds) override;
  void onHUDRender(Scene*) override;

private:
  std::string label;
  Pip::Font font;
  Pip::Path frame;
};

#endif
