#include "menu.h"
#include "pipsystem.h"
#include "scene.h"

Menu::Item::Item(const std::string& label, Menu* parent)
: value(label), button(new TextButton(label, parent))
{
  button->isVisible = false;
  button->alignLeft = true;
  button->onClicked = [this, parent]{ parent->onItemButtonClicked(this); };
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
  itemsDirty = true;
}

void Menu::removeItem(const std::string& item)
{
  std::erase_if(items, [item](const Item& i) { return i.value == item; });
  itemsDirty = true;
}

void Menu::onBoundsChanged(const Pip::RectF& rect)
{
  button.setBounds({ 0, 0, rect.width, rect.height });
  updateItems();
}

void Menu::updateItems()
{
  itemsDirty = false;

  auto [bx, by, bw, bh] = windowBounds();
  float ww = PIP->currentScene->screenRect().width;
  float wh = PIP->currentScene->screenRect().height;

  float lw = bw, lh = 0;
  for (auto& item : items) {
    auto [x, y, w, h] = item.button->font.textBounds(item.value);
    w = w - x + 4;
    h = h - y - 4;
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
    PIP->pushModal(this);
  } else {
    PIP->releaseModal(this);
  }
  button.isLockedDown = isOpen;
  for (auto& item : items) {
    item.button->isVisible = isOpen;
  }
}

void Menu::onItemButtonClicked(Item* item)
{
  if (isOpen) {
    onMenuClicked();
    if (isSelector) {
      button.label = item->value;
    }
    if (onItemClicked)
      onItemClicked(item->value);
  }
}
