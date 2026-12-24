#ifndef PIP_FRAME_H
#define PIP_FRAME_H

#include "ecs/hudentity.h"
#include "geometry.h"

class Frame : public HUDEntity
{
public:
  Frame(const HUDParent& parent = nullptr);
  Frame(const Pip::RectF& bounds, const HUDParent& parent = nullptr);

  void onBoundsChanged(const Pip::RectF& bounds) override;
  void onHUDRender(Scene*) override;

  NVGcolor strokeColor, fillColor;

private:
  Pip::Path frame;
};

#endif
