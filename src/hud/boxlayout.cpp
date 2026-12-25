#include "boxlayout.h"
#include "pipsystem.h"

// Unlike Qt's BoxLayout, doesn't resize elements.
// Each element's size is treated as its cell's minimum size.
// Space is distributed between the layout cells based on size and stretch,
// and the element is positioned within the cell based on the anchor.

BoxLayout::Item::Item(HUDElement* element, float stretch, int anchor)
: handle(element ? element->handle() : HUDElement::Handle()), stretch(stretch), anchor(anchor)
{
  // initializers only
}

BoxLayout::BoxLayout(bool horizontal, const HUDParent& parent)
: HUDEntity(parent), isHorizontal(horizontal), itemsDirty(false)
{
  // initializers only
}

void BoxLayout::addItem(HUDElement* element, float stretch)
{
  if (stretch < 0)
    stretch = 0;
  itemsDirty = true;
  element->setParent(this);
  element->setAnchor(HUDElement::None);
  items.emplace_back(element, stretch, defaultAlign);
}

void BoxLayout::addStretch(float stretch)
{
  if (stretch < 0)
    stretch = 0;
  itemsDirty = true;
  items.emplace_back(nullptr, -stretch, defaultAlign);
}

void BoxLayout::removeItem(HUDElement* element)
{
  itemsDirty = true;
  for (auto iter = items.begin(); iter != items.end(); iter++) {
    if (iter->handle.get() == element) {
      items.erase(iter);
      return;
    }
  }
}

void BoxLayout::setItemAlign(HUDElement* element, int align)
{
  for (auto iter = items.begin(); iter != items.end(); iter++) {
    if (iter->handle.get() == element) {
      iter->anchor = align;
      return;
    }
  }
}

void BoxLayout::onBoundsChanged(const Pip::RectF& rect)
{
  itemsDirty = true;
  updateItems();
}

void BoxLayout::onChildBoundsChanged(const Pip::RectF& rect)
{
  onBoundsChanged(rect);
}

void BoxLayout::onUpdate(float)
{
  if (itemsDirty)
    updateItems();
}

void BoxLayout::updateItems()
{
  for (int i = 0; i < items.size(); i++) {
    const Item& item = items[i];
    if (!item.handle && item.stretch >= 0) {
      // item was destroyed
      items.erase(items.begin() + i);
      --i;
    }
  }

  if (!PIP || !PIP->currentScene) {
    itemsDirty = true;
    return;
  }

  itemsDirty = false;
  if (items.empty())
    return;

  updateItemsUnguarded();
}

void BoxLayout::updateItemsUnguarded()
{
  int minW = 0, minH = 0;
  if (isHorizontal)
    minW = (items.size() - 1) * spacing;
  else
    minH = (items.size() - 1) * spacing;

  float totalStretch = 0;

  for (Item& item : items) {
    totalStretch += std::abs(item.stretch);
    if (!item.handle) {
      item.size = 0;
      if (isHorizontal)
        minW += spacing;
      else
        minH += spacing;
      continue;
    }
    auto [_x, _y, w, h] = item.handle->bounds();
    if (isHorizontal) {
      item.size = w;
      minW += w;
      if (minH < h)
        minH = h;
    } else {
      item.size = h;
      minH += h;
      if (minW < w)
        minW = w;
    }
  }

  int bw = bounds().width;
  int bh = bounds().height;

  if (bw < minW || bh < minH) {
    resize(minW, minH);
    return;
  }

  int numCells = items.size();
  bool ignoreStretch = totalStretch <= 0;
  float span = (isHorizontal ? bw : bh) - ((numCells - 1) * spacing);
  int fixed = 0;
  if (ignoreStretch) {
    totalStretch = numCells;
  } else {
    for (Item& item : items) {
      if (item.stretch == 0) {
        item.sizeLocked = true;
        span -= item.size;
      } else {
        item.sizeLocked = false;
      }
    }
  }

  bool done = false;
  float cellSize = span / totalStretch;
  while (!done) {
    done = true;
    for (Item& item : items) {
      if (item.sizeLocked)
        continue;
      float stretch = std::abs(item.stretch);
      float cell = (ignoreStretch ? 1 : stretch) * cellSize;
      if (cell < item.size) {
        item.sizeLocked = true;
        span -= item.size;
        totalStretch -= stretch;
        done = false;
      }
    }
    cellSize = span / totalStretch;
  }

  for (Item& item : items) {
    if (!item.sizeLocked) {
      item.size = (ignoreStretch ? 1 : std::abs(item.stretch)) * cellSize;
    }
  }

  float p = -spacing;
  float cellX = 0, cellY = 0, cellW = bw, cellH = bh;
  for (Item& item : items) {
    p += spacing;
    if (!item.handle) {
      p += item.size;
      continue;
    }

    auto [x, y, w, h] = item.handle->bounds();
    if (isHorizontal) {
      cellX = p;
      cellW = item.size;
    } else {
      cellY = p;
      cellH = item.size;
    }
    p += item.size;

    switch (item.anchor & VerticalMask) {
      case Anchor::North:
        y = 0;
        break;
      case Anchor::South:
        y = cellH - h;
        break;
      default:
        y = (cellH - h) / 2;
        break;
    }

    switch (item.anchor & HorizontalMask) {
      case Anchor::West:
        x = 0;
        break;
      case Anchor::East:
        x = cellW - w;
        break;
      default:
        x = (cellW - w) / 2;
        break;
    }

    item.handle->move(cellX + x, cellY + y);
  }

  bounds();
}
