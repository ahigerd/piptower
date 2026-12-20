#ifndef PIP_VIEWAXES_H
#define PIP_VIEWAXES_H

#include "ecs/hudentity.h"
#include "textbutton.h"

class ViewAxes : public HUDEntity
{
public:
  ViewAxes(const HUDParent& parent = nullptr);

  void onBoundsChanged(const Pip::RectF& bounds) override;

  std::function<void(float, float)> setCamera;

  TextButton vPX, vMX, vPY, vMY, vPZ, vMZ;
};

#endif
