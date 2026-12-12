#include "entity.h"
#include "pipsystem.h"

BaseComponent::BaseComponent(Entity* entity, std::type_index typeIndex)
: entity(entity), typeIndex(typeIndex)
{
  // initializers only
}

BaseComponent::~BaseComponent()
{
  if (!entity)
    return;
  auto iter = entity->rawComponents.find(typeIndex);
  if (iter != entity->rawComponents.end()) {
    if (iter->second == this) {
      entity->rawComponents.erase(iter);
    }
  }
}

void BaseComponent::onUpdate(float deltaTime)
{
  // base implementation does nothing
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

void Entity::update(float deltaTime)
{
  for (auto& [_, c] : rawComponents) {
    c->onUpdate(deltaTime);
  }
  onUpdate(deltaTime);
}

void Entity::onUpdate(float deltaTime)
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
