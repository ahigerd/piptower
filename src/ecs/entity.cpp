#include "entity.h"
#include "pipsystem.h"

BaseComponent::BaseComponent(Entity* entity, std::type_index typeIndex)
: entity(entity), typeIndex(typeIndex)
{
  // initializers only
}

BaseComponent::~BaseComponent()
{
  auto iter = entity->rawComponents.find(typeIndex);
  if (iter != entity->rawComponents.end()) {
    // Make sure this component hasn't been replaced
    if (iter->second.get() == this) {
      auto _ = iter->second.release();
      entity->rawComponents.erase(iter);
    }
  }
}

Entity::Entity()
: handleOwner(this), disabled(false)
{
  // initializers only
}

Entity::~Entity()
{
  PIP->remove(this);
}

void Entity::start(Scene*)
{
  // base implementation does nothing
}

void Entity::update(float)
{
  // base implementation does nothing
}

Entity::Handle Entity::parent() const
{
  return parentEntity;
}

void Entity::setParent(Entity* p)
{
  if (!p) {
    parentEntity.reset();
    transform.parent.reset();
    return;
  }
  parentEntity = p->handleOwner.get();
  transform.parent = p->transform.handle();
}

bool Entity::isDisabled() const
{
  if (disabled)
    return true;
  if (parentEntity)
    return parentEntity->isDisabled();
  return false;
}

void Entity::setDisabled(bool disable)
{
  disabled = disable;
}
