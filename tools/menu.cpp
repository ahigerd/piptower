#include "menu.h"
#include "pipsystem.h"
#include "scene.h"

Menu::Item::Item(const std::string& label, Menu* parent)
: value(label), button(new TextButton(label, parent))
{
  button->setVisible(false);
  button->alignLeft = true;
  button->onClicked = [label, parent]{ parent->onItemButtonClicked(label); };
}

Menu::Menu(const std::string& label, const HUDParent& parent)
: HUDEntity(parent), button(label, this), itemsDirty(false), isOpen(false)
{
  button.setAnchor(HUDElement::Fill);
  button.onClicked = [this]{ onMenuClicked(); };
  auto [x, y, w, h] = button.font.textBounds(label);
  setBounds({ 0, 0, w - x + 16, h - y });
}

void Menu::clear()
{
  items.clear();
}

void Menu::addItem(const std::string& item)
{
  if (isSelector && items.empty())
    button.label = item;
  items.emplace_back(item, this);
  if (scene)
    scene->add(items.back().button.get());
  itemsDirty = true;
}

void Menu::removeItem(const std::string& item)
{
  std::erase_if(items, [item](const Item& i) { return i.value == item; });
  itemsDirty = true;
}

std::string Menu::currentItem() const
{
  if (isSelector)
    return button.label;
  return std::string();
}

void Menu::setCurrentItem(const std::string& value)
{
  if (isSelector) {
    button.label = value;
    itemsDirty = true;
    updateGeometry(true);
  }
}

void Menu::onStart(Scene* scene)
{
  this->scene = scene;
  HUDEntity::onStart(scene);
}

void Menu::onBoundsChanged(const Pip::RectF& rect)
{
  button.setBounds({ 0, 0, rect.width, rect.height });
  updateItems();
}

void Menu::updateItems()
{
  if (!PIP || !PIP->currentScene) {
    itemsDirty = true;
    return;
  }

  itemsDirty = false;

  auto [bx, by, bw, bh] = windowBounds();
  float ww = PIP->currentScene->screenRect().width;
  float wh = PIP->currentScene->screenRect().height;

  float lw = bw, lh = 0;
  for (auto& item : items) {
    auto [x, y, w, h] = item.button->font.textBounds(item.value);
    w += 8;
    h += 8;
    if (w > lw)
      lw = w;
    if (h > lh)
      lh = h;
  }
  lh = std::ceil(lh);
  if (isSelector && bw < lw) {
    resize(lw, bh);
    return;
  }

  float x = 0;
  if (bx + lw > ww) {
    x = bw - lw;
  }

  float y = bh;
  float totalH = items.size() * lh;
  if (y + by + totalH > wh) {
    y = -totalH;
  }

  for (auto& item : items) {
    item.button->setBounds({ x, y, lw, lh });
    y += lh;
  }
}

void Menu::onUpdate(float)
{
  button.alignLeft = isSelector;

  if (itemsDirty && !items.empty())
    updateItems();
}

void Menu::mouseDownEvent(Pip::MouseEvent* event)
{
  // Only triggers on background clicks
  if (isOpen)
    onMenuClicked();
}

void Menu::onMenuClicked()
{
  isOpen = !isOpen;
  if (isOpen) {
    itemsDirty = true;
    updateItems();
    PIP->pushModal(this);
  } else {
    PIP->releaseModal(this);
  }
  button.isLockedDown = isOpen;
  for (auto& item : items) {
    item.button->setVisible(isOpen);
    if (isSelector) {
      item.button->isLockedDown = (item.button->label == button.label);
    }
  }
}

void Menu::onItemButtonClicked(const std::string& value)
{
  if (isOpen) {
    onMenuClicked();
    if (isSelector) {
      button.label = value;
    }
    onItemClicked(value);
  }
}
