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

void BoxLayout::onUpdate(float)
{
  if (itemsDirty)
    updateItems();
}

void BoxLayout::updateItems()
{
  if (!isVisible || !PIP || !PIP->currentScene) {
    itemsDirty = true;
    return;
  }

  itemsDirty = false;
  if (items.empty())
    return;

  int minW = 0, minH = 0;
  if (isHorizontal)
    minW = -spacing;
  else
    minH = -spacing;

  std::vector<float> cells;
  float totalStretch = 0;

  for (int i = 0; i < items.size(); i++) {
    const Item& item = items[i];
    if (!item.handle && item.stretch >= 0) {
      // item was destroyed
      items.erase(items.begin() + i);
    }
  }

  for (const Item& item : items) {
    totalStretch += item.stretch;
    if (!item.handle) {
      cells.push_back(0);
      continue;
    }
    auto [x, y, w, h] = item.handle->bounds();
    if (isHorizontal) {
      cells.push_back(w);
      minW += w + spacing;
      if (minH < h)
        minH = h;
    } else {
      cells.push_back(h);
      minH += h + spacing;
      if (minW < w)
        minW = w;
    }
  }

  int bw = bounds().width;
  int bh = bounds().height;

  if (bw < minW || bh < minH) {
    resize(minW, minH);
    bw = minW;
    bh = minH;
  }

  int numCells = items.size();
  float span = (isHorizontal ? bw : bh) - ((numCells - 1) * spacing);
  float baseCell = span / numCells;
  float remaining = span;
  int fixed = 0;
  for (float cell : cells) {
    if (cell > baseCell) {
      remaining -= cell;
      fixed++;
    }
  }
  baseCell = remaining / (numCells - fixed);

  float p = -spacing;
  float cellX = 0, cellY = 0, cellW = bw, cellH = bh;
  for (Item& item : items) {
    p += spacing;
    if (!item.handle) {
      p += baseCell;
      continue;
    }
    auto [x, y, w, h] = item.handle->bounds();
    if (isHorizontal) {
      cellX = p;
      cellW = baseCell;
      if (cellW < w)
        cellW = w;
      p += cellW;
    } else {
      cellY = p;
      cellH = baseCell;
      if (cellH < h)
        cellH = h;
      p += cellH;
    }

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
