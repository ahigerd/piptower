#ifndef PIP_MOUSEBUTTONLISTENER_H
#define PIP_MOUSEBUTTONLISTENER_H

namespace Pip {
class MouseEvent;
}

class MouseButtonListener
{
public:
  MouseButtonListener();
  virtual ~MouseButtonListener();

  virtual void mouseDownEvent(Pip::MouseEvent* event);
  virtual void mouseUpEvent(Pip::MouseEvent* event);
};

#endif
