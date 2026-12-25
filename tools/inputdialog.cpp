#include "inputdialog.h"
#include "pipsystem.h"

InputDialog::InputDialog(const std::string& title, const HUDParent& parent)
: Frame({ 0, 0, 400, 100 }, parent), vbox(false, this), hbox(true, &vbox), label(title, &vbox), editor(&vbox), ok("  OK  ", &hbox), cancel("Cancel", &hbox)
{
  setVisible(false);
  setAnchor(HUDElement::Center);

  hbox.addStretch(1);
  hbox.addItem(&ok, 0);
  hbox.addItem(&cancel, 0);
  hbox.addStretch(1);
  vbox.addItem(&label, 1);
  vbox.addItem(&editor, 1);
  vbox.addItem(&hbox, 1);

  vbox.setAnchor(HUDElement::Fill);

  ok.onClicked = [this]{ accept(); };
  cancel.onClicked = [this]{ reject(); };

  editor.onEnterPressed = [this](const std::string&){ accept(); };
  editor.onEscapePressed = [this]{ reject(); };
}

void InputDialog::onBoundsChanged(const Pip::RectF& rect)
{
  Frame::onBoundsChanged(rect);
  editor.resize(rect.width - 16, editor.bounds().height);
}

void InputDialog::setTitle(const std::string& title)
{
  label.text = title;
  label.setBounds(label.font.textBounds(title));
  updateGeometry(true);
}

void InputDialog::open()
{
  editor.clear();
  setVisible(true);
  PIP->pushModal(this);
  PIP->pushKeyboard(&editor);
}

void InputDialog::accept()
{
  setVisible(false);
  PIP->releaseModal(this);
  onAccepted(editor.text);
}

void InputDialog::reject()
{
  setVisible(false);
  PIP->releaseModal(this);
  onRejected();
}
