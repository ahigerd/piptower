#include "viewaxes.h"

ViewAxes::ViewAxes(const HUDParent& parent)
: HUDEntity(parent),
  vPX("+X", this), vMX("-X", this),
  vPY("+Y", this), vMY("-Y", this),
  vPZ("+Z", this), vMZ("-Z", this)
{
  vPY.onClicked = [this]{ setCamera(0, M_PI / 2); };
  vMZ.onClicked = [this]{ setCamera(M_PI, 0); };
  vPZ.onClicked = [this]{ setCamera(0, 0); };
  vMX.onClicked = [this]{ setCamera(M_PI / 2, 0); };
  vPX.onClicked = [this]{ setCamera(M_PI / -2, 0); };
  vMY.onClicked = [this]{ setCamera(0, M_PI / -2); };
}

void ViewAxes::onBoundsChanged(const Pip::RectF& bounds)
{
  float w = bounds.width;
  float h = bounds.height;
  float w3 = w / 3;
  float h3 = h / 3;
  float h6 = h / 6;
  float x2 = w - w3;
  float y2 = h6 + h3;
  float y3 = h - h3;
  vPY.setBounds({ w3, 0, w3, h3 });
  vMZ.setBounds({ 0, h6, w3, h3 });
  vPZ.setBounds({ x2, h6, w3, h3 });
  vMX.setBounds({ 0, y2, w3, h3 });
  vPX.setBounds({ x2, y2, w3, h3 });
  vMY.setBounds({ w3, y3, w3, h3 });
}
