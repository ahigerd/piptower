#ifndef PIP_INPUTDIALOG_H
#define PIP_INPUTDIALOG_H

#include "frame.h"
#include "hud/boxlayout.h"
#include "hud/label.h"
#include "textbutton.h"
#include "textedit.h"

class InputDialog : public Frame
{
public:
  InputDialog(const std::string& title, const HUDParent& parent = nullptr);

  void onBoundsChanged(const Pip::RectF& rect) override;

  void open();
  void accept();
  void reject();
  std::function<void(const std::string&)> onAccepted;
  std::function<void()> onRejected;

private:
  BoxLayout vbox, hbox;
  Label label;
  TextEdit editor;
  TextButton ok, cancel;
};

#endif
