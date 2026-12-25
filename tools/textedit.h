#ifndef PIP_TEXTEDIT_H
#define PIP_TEXTEDIT_H

#include "frame.h"
#include "delegate.h"
#include "keyboardlistener.h"
#include "mousebuttonlistener.h"

class TextEdit : public Frame, public KeyboardListener, public MouseButtonListener
{
public:
  TextEdit(const HUDParent& parent = nullptr);

  Pip::Font font;
  std::string text;

  bool isFocused() const;

  void clear();

  void onUpdate(float deltaTime) override;
  void onHUDRender(Scene*) override;
  void onBoundsChanged(const Pip::RectF& bounds) override;

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void keyPressEvent(Pip::KeyEvent* event) override;
  void typeEvent(Pip::KeyEvent* event) override;

  Delegate<const std::string&> onEnterPressed;
  Delegate<> onEscapePressed;

private:
  Pip::Path frame, cursor;
  bool wasFocused;
  float blinkTimer;
  float cursorPos;
  int cursorIndex;
};

#endif
