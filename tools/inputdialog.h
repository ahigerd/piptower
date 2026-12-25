#ifndef PIP_INPUTDIALOG_H
#define PIP_INPUTDIALOG_H

#include "frame.h"
#include "delegate.h"
#include "hud/boxlayout.h"
#include "hud/label.h"
#include "textbutton.h"
#include "textedit.h"

class InputDialog : public Frame
{
public:
  InputDialog(const std::string& title, const HUDParent& parent = nullptr);

  void onBoundsChanged(const Pip::RectF& rect) override;

  void setTitle(const std::string& title);

  void open();
  void accept();
  void reject();
  Delegate<const std::string&> onAccepted;
  Delegate<> onRejected;

private:
  BoxLayout vbox, hbox;
  Label label;
  TextEdit editor;
  TextButton ok, cancel;
};

#endif
