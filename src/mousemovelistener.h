#ifndef PIP_MOUSEMOVELISTENER_H
#define PIP_MOUSEMOVELISTENER_H

namespace Pip {
class MouseEvent;
}

class MouseMoveListener
{
public:
  MouseMoveListener();
  virtual ~MouseMoveListener();

  virtual void mouseMoveEvent(Pip::MouseEvent* event);
  virtual void enterEvent(Pip::MouseEvent* event);
  virtual void leaveEvent(Pip::MouseEvent* event);

  bool containsMouse() const { return m_containsMouse; }

private:
  friend class PipSystem;
  bool m_containsMouse;
};

#endif
