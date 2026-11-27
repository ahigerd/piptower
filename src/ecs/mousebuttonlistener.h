#ifndef PIP_MOUSEBUTTONLISTENER_H
#define PIP_MOUSEBUTTONLISTENER_H

#include "entity.h"

namespace Pip {
class MouseEvent;
}

class MouseButtonListener : public Component<MouseButtonListener>
{
public:
  MouseButtonListener(Entity* entity);
  virtual ~MouseButtonListener();

  virtual void mouseDownEvent(Pip::MouseEvent* event);
  virtual void mouseUpEvent(Pip::MouseEvent* event);

  bool containsMouse() const { return m_containsMouse; }

private:
  friend class PipSystem;
  bool m_containsMouse;
};

#endif
