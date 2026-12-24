#include "textedit.h"
#include "event.h"
#include "pipsystem.h"
#include <GLFW/glfw3.h>

TextEdit::TextEdit(const HUDParent& parent)
: Frame({ 0, 0, 100, 24 }, parent), font("NotoSans-Regular", 16), wasFocused(false), blinkTimer(0), cursorPos(4), cursorIndex(0)
{
  // initializers only
}

bool TextEdit::isFocused() const
{
  return PIP->keyboardFocus() == this;
}

void TextEdit::clear()
{
  text.clear();
  cursorPos = 4;
  cursorIndex = 0;
  blinkTimer = 1.f;
}

void TextEdit::onUpdate(float deltaTime)
{
  if (!isFocused()) {
    blinkTimer = 0;
    if (wasFocused) {
      PIP->releaseKeyboard(this);
      wasFocused = false;
    }
    return;
  }
  blinkTimer -= deltaTime;
  if (blinkTimer < 0)
    blinkTimer += 1.f;
}

void TextEdit::onHUDRender(Scene* scene)
{
  Frame::onHUDRender(scene);

  auto [x, y, w, h] = windowBounds();

  setStrokeStyle(strokeColor);
  if (blinkTimer >= 0.5f) {
    cursor.apply({ x + cursorPos, y });
    stroke();
  }

  font.makeCurrent();
  setTextAlign(NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);
  nvgScissor(PIP->nvgContext(), x + 2, y + 2, w - 4, h - 4);
  drawText(text, { x + 2, y + h / 2 + 2 });
}

void TextEdit::onBoundsChanged(const Pip::RectF& bounds)
{
  Frame::onBoundsChanged(bounds);
  cursor.clear();
  cursor.rect({ 0, 4, 0, bounds.height - 8 });
}

void TextEdit::mouseDownEvent(Pip::MouseEvent* event)
{
  wasFocused = true;
  PIP->pushKeyboard(this);
  float x = event->pos.x - 4 - windowOffset().x;
  float lt = 2;
  for (int i = 0; i < text.size(); i++) {
    float t = font.textAdvance(text[i]);
    if (lt + t * .5f > x) {
      cursorIndex = i;
      cursorPos = lt;
      break;
    }
    lt += t;
  }
}

void TextEdit::typeEvent(Pip::KeyEvent* event)
{
  text.insert(cursorIndex, 1, char(event->key));
  cursorIndex++;
  cursorPos += font.textAdvance(char(event->key));
  blinkTimer = 1.0f;
}

void TextEdit::keyPressEvent(Pip::KeyEvent* event)
{
  blinkTimer = 1.0f;
  switch (event->key) {
  case GLFW_KEY_BACKSPACE:
  case GLFW_KEY_LEFT:
    if (cursorIndex > 0) {
      char ch = text[cursorIndex - 1];
      if (event->key == GLFW_KEY_BACKSPACE)
        text.erase(cursorIndex - 1, 1);
      cursorIndex--;
      if (cursorIndex == 0)
        cursorPos = 4;
      else
        cursorPos = font.textAdvance(text.substr(0, cursorIndex)) + 2;
    }
    break;
  case GLFW_KEY_DELETE:
    if (cursorIndex < text.size()) {
      text.erase(cursorIndex, 1);
    }
    break;
  case GLFW_KEY_RIGHT:
    if (cursorIndex < text.size()) {
      cursorIndex++;
      cursorPos = font.textAdvance(text.substr(0, cursorIndex)) + 2;
    }
    break;
  case GLFW_KEY_ESCAPE:
    PIP->releaseKeyboard(this);
    wasFocused = false;
    if (onEscapePressed) {
      onEscapePressed();
    }
    break;
  case GLFW_KEY_ENTER:
  case GLFW_KEY_KP_ENTER:
    if (onEnterPressed) {
      onEnterPressed(text);
    }
    break;
  case GLFW_KEY_V:
    if (event->modifiers & GLFW_MOD_CONTROL) {
      std::string clip = glfwGetClipboardString(PIP->glfwWindow());
      text.insert(cursorIndex, clip);
      cursorIndex += clip.size();
      cursorPos = font.textAdvance(text.substr(0, cursorIndex)) + 2;
    }
  }
}
