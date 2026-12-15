#ifndef PIP_LABEL_H
#define PIP_LABEL_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"

class Label : public Entity, public HUDElement
{
public:
  Label(const std::string& text, HUDElement* parent = nullptr);

  Pip::Font font;
  std::string text;

  void onHUDRender(Scene*);
};

#endif
