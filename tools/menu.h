#ifndef PIP_MENU_H
#define PIP_MENU_H

#include "ecs/hudentity.h"
#include "textbutton.h"
#include <deque>
#include <memory>

class Menu : public HUDEntity, public MouseButtonListener
{
  struct Item;
public:
  Menu(const std::string& label, const HUDParent& parent = nullptr);

  void clear();
  void addItem(const std::string& item);
  void removeItem(const std::string& item);

  std::string currentItem() const;
  void setCurrentItem(const std::string& item);

  void onStart(Scene* scene) override;
  void onBoundsChanged(const Pip::RectF& rect) override;
  void onUpdate(float) override;

  void mouseDownEvent(Pip::MouseEvent* event) override;

  std::function<void(const std::string&)> onItemClicked;
  bool isSelector = false;

private:
  void updateItems();
  void onMenuClicked();
  void onItemButtonClicked(const std::string& value);

  struct Item {
    Item() = default;
    Item(Item&&) = default;
    Item(const std::string& label, Menu* parent);

    Item& operator=(Item&&) = default;

    std::string value;
    std::unique_ptr<TextButton> button;
  };

  TextButton button;
  std::deque<Item> items;
  Scene* scene;
  bool itemsDirty;
  bool isOpen;

  friend class Menu::Item;
};

#endif
