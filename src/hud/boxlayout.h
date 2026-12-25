#ifndef PIP_VBOXLAYOUT_H
#define PIP_VBOXLAYOUT_H

#include "ecs/hudentity.h"
#include "testable.h"
#include <deque>

class BoxLayout : public HUDEntity
{
public:
  BoxLayout(bool horizontal, const HUDParent& parent = nullptr);

  int defaultAlign = HUDElement::Center;
  float spacing = 2;

  void addItem(HUDElement* element, float stretch = 1);
  void addStretch(float stretch = 1);
  void removeItem(HUDElement* element);
  void setItemAlign(HUDElement* element, int align);

  void onChildBoundsChanged(const Pip::RectF& rect) override;
  void onBoundsChanged(const Pip::RectF& rect) override;
  void onUpdate(float) override;

TEST_ONLY:
  void updateItems();
  void updateItemsUnguarded();

  struct Item {
    Item() = default;
    Item(Item&&) = default;
    Item(HUDElement* element, float stretch, int anchor);

    Item& operator=(Item&&) = default;

    HUDElement::Handle handle;
    float stretch;
    int anchor;
    float size;
    bool sizeLocked;
  };

  std::deque<Item> items;
  bool isHorizontal;
  bool itemsDirty;
};

#endif
