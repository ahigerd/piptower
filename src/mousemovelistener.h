#ifndef PIP_MOUSEMOVELISTENER_H
#define PIP_MOUSEMOVELISTENER_H

namespace Pip {
class MouseEvent;
}

class MouseMoveListener
{
public:
  static bool isMouseTracking();

  MouseMoveListener(bool tracking = true);
  virtual ~MouseMoveListener();

  virtual void mouseMoveEvent(Pip::MouseEvent* event);
  virtual void enterEvent(Pip::MouseEvent* event);
  virtual void leaveEvent(Pip::MouseEvent* event);

  bool containsMouse() const { return m_containsMouse; }
  bool isTracking() const { return m_tracking; }

private:
  friend class PipSystem;
  bool m_containsMouse;
  bool m_tracking;
};

#endif
