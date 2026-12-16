#ifndef PIP_EVENT_H
#define PIP_EVENT_H

#include "geometry.h"

namespace Pip {

class Event
{
public:
  enum TypeGroup {
    MouseGroup = 0x0100,
    KeyboardGroup = 0x0200,
  };

  enum Type {
    MouseDown = MouseGroup | 0,
    MouseUp = MouseGroup | 1,
    MouseMove = MouseGroup | 2,
    Enter = MouseGroup | 3,
    Leave = MouseGroup | 4,

    KeyPress = KeyboardGroup | 0,
    KeyRelease = KeyboardGroup | 1,
    KeyRepeat = KeyboardGroup | 2,
    KeyType = KeyboardGroup | 3,
  };

  virtual ~Event();

  const Type type;

  inline bool isMouse() const { return (int(type) & int(MouseGroup)) != 0; }
  inline bool isKeyboard() const { return (int(type) & int(KeyboardGroup)) != 0; }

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

class KeyEvent : public Event
{
public:
  KeyEvent(Event::Type type, int key, int scancode, int modifiers);

  int key;
  int scancode;
  int modifiers;
};

}

#endif
