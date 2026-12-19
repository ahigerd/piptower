#ifndef PIP_LABEL_H
#define PIP_LABEL_H

#include "ecs/hudentity.h"

class Label : public HUDEntity
{
public:
  Label(const std::string& text, const HUDParent& parent = nullptr);

  Pip::Font font;
  std::string text;
  NVGcolor color;

  void onHUDRender(Scene*) override;
};

#endif
