#ifndef PIP_TEXTBUTTON_H
#define PIP_TEXTBUTTON_H

#include "hud/abstractbutton.h"

class TextButton : public AbstractButton
{
public:
  TextButton(const std::string& label, const HUDParent& parent = nullptr);

  void onBoundsChanged(const Pip::RectF& bounds) override;
  void onHUDRender(Scene*) override;

  bool isLockedDown;
  bool alignLeft = false;
  Pip::Font font;
  std::string label;

private:
  Pip::Path frame;
};

#endif
