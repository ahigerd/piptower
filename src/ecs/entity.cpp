#include "entity.h"
#include "pipsystem.h"
#include "renderer.h"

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
  auto iter2 = std::find(entity->unstartedComponents.begin(), entity->unstartedComponents.end(), this);
  if (iter2 != entity->unstartedComponents.end()) {
    entity->unstartedComponents.erase(iter2);
  }
}

void BaseComponent::onStart(Scene* scene)
{
  // base implementation does nothing
}

void BaseComponent::onUpdate(float deltaTime)
{
  // base implementation does nothing
}

Entity::Entity()
: handleOwner(this), currentScene(nullptr), disabled(false)
{
  // initializers only
}

Entity::~Entity()
{
  if (parentEntity)
    parentEntity->removeChild(this);
  if (!PipSystem::isShuttingDown())
    PIP->remove(this);
}

void Entity::deleteLater()
{
  PIP->deleteLater(this);
}

void Entity::startComponents()
{
  if (!currentScene)
    return;

  while (!unstartedComponents.empty()) {
    BaseComponent* c = unstartedComponents.front();
    unstartedComponents.erase(unstartedComponents.begin());
    c->onStart(currentScene);
  }
}

void Entity::start(Scene* scene)
{
  currentScene = scene;
  startComponents();
  onStart(scene);
  startComponents();
}

void Entity::onStart(Scene*)
{
  // base implementation does nothing
}

void Entity::update(float deltaTime)
{
  startComponents();
  for (auto& [_, c] : rawComponents) {
    c->onUpdate(deltaTime);
  }
  onUpdate(deltaTime);
}

void Entity::onUpdate(float deltaTime)
{
  // base implementation does nothing
}

Entity::Handle Entity::handle()
{
  return handleOwner.get();
}

Entity::Handle Entity::parent() const
{
  return parentEntity;
}

void Entity::setParent(Entity* p)
{
  if (parentEntity) {
    parentEntity->removeChild(this);
  }
  if (!p) {
    parentEntity.reset();
    transform.parent.reset();
    return;
  }
  parentEntity = p->handleOwner.get();
  transform.parent = p->transform.handle();
  parentEntity->addChild(this);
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

Pip::RectF Entity::screenRect() const
{
  Pip::RectF result;

  Renderer* r = component<Renderer>();
  if (r) {
    result = r->screenRect();
  }

  for (const Entity* child : childEntities) {
    result.unite(child->screenRect());
  }

  return result;
}

void Entity::addChild(Entity* child)
{
  auto iter = std::find(childEntities.begin(), childEntities.end(), child);
  if (iter == childEntities.end())
    childEntities.push_back(child);
}

void Entity::removeChild(Entity* child)
{
  auto iter = std::find(childEntities.begin(), childEntities.end(), child);
  if (iter != childEntities.end())
    childEntities.erase(iter);
}
