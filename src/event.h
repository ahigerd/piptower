#ifndef PIP_EVENT_H
#define PIP_EVENT_H

#include "geometry.h"

namespace Pip {

class Event
{
public:
  enum TypeGroup {
    MouseGroup = 0x0100,
  };

  enum Type {
    MouseDown = MouseGroup | 0,
    MouseUp = MouseGroup | 1,
    MouseMove = MouseGroup | 2,
    Enter = MouseGroup | 3,
    Leave = MouseGroup | 4,
  };

  virtual ~Event();

  const Type type;

  inline bool isMouse() const { return (int(type) & int(MouseGroup)) != 0; }

protected:
  Event(Type type);
  Event(const Event&) = delete;
  Event(Event&&) = delete;
};

class MouseEvent : public Event
{
public:
  MouseEvent(Event::Type type, double x, double y);
  MouseEvent(Event::Type type, int button, int modifiers);

  Pip::PointF pos;
  int button;
  int buttons;
  int modifiers;
};

}

#endif
