#include "hudentity.h"

HUDParent::HUDParent(HUDElement* e)
: parentEntity(nullptr), parentElement(e)
{
  if (e)
    parentEntity = e->entity;
}

HUDParent::HUDParent(Entity* e)
: parentEntity(e)
{
  if (e)
    parentElement = e->component<HUDElement>();
}

HUDParent::HUDParent(HUDEntity* e)
: parentElement(e), parentEntity(e)
{
  // initializers only
}

HUDParent::HUDParent(std::nullptr_t)
{
  // default initializers only
}

HUDEntity::HUDEntity(const HUDParent& parent)
: HUDElement(this)
{
  setParent(parent);
}

HUDEntity::HUDEntity(const Pip::RectF& bounds, const HUDParent& parent)
: HUDElement(this, bounds)
{
  setParent(parent);
}

void HUDEntity::setParent(HUDElement* parent)
{
  HUDElement::setParent(parent);
  if (parent)
    Entity::setParent(parent->entity);
}

void HUDEntity::setParent(Entity* parent)
{
  Entity::setParent(parent);
  if (!parent)
    return;
  HUDElement* hud = parent->component<HUDElement>();
  if (hud) {
    HUDElement::setParent(hud);
  }
}

void HUDEntity::setParent(const HUDParent& parent)
{
  if (parent.parentElement)
    setParent(parent.parentElement);
  else
    setParent(parent.parentEntity);
}

void HUDEntity::onStart(Scene* scene)
{
  // Explicitly forward to the superclass implementation
  HUDElement::onStart(scene);
}

void HUDEntity::onUpdate(float deltaTime)
{
  // Explicitly forward to the superclass implementation
  HUDElement::onUpdate(deltaTime);
}
