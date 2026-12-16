#ifndef PIP_KEYBOARDLISTENER_H
#define PIP_KEYBOARDLISTENER_H

namespace Pip {
class KeyEvent;
}

class KeyboardListener
{
public:
  KeyboardListener();
  virtual ~KeyboardListener();

  virtual void keyPressEvent(Pip::KeyEvent* event);
  virtual void keyReleaseEvent(Pip::KeyEvent* event);
  virtual void typeEvent(Pip::KeyEvent* event);
};

#endif
