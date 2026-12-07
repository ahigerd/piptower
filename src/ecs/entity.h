#ifndef PIP_ENTITY_H
#define PIP_ENTITY_H

#include "handle.h"
#include "transform.h"
#include <concepts>
#include <map>
#include <memory>
#include <typeindex>

class Entity;
class Scene;

class BaseComponent
{
protected:
  BaseComponent(Entity* entity, std::type_index typeIndex);

  template <typename DERIVED>
  void addToEntity();

public:
  virtual ~BaseComponent();

  Entity* const entity;

private:
  std::type_index typeIndex;
};

template <typename CRTP>
class Component : public BaseComponent
{
protected:
  Component(Entity* entity) : BaseComponent(entity, typeid(CRTP)) { addToEntity<CRTP>(); }

public:
  using Handle = HandleOwner<CRTP>::Handle;
};

class Entity
{
public:
  using Handle = HandleOwner<Entity>::Handle;

  Entity();
  virtual ~Entity();

  template <typename COMPONENT>
  requires std::derived_from<COMPONENT, BaseComponent>
  COMPONENT* component() const
  {
    auto iter = rawComponents.find(std::type_index(typeid(COMPONENT)));
    if (iter == rawComponents.end())
      return nullptr;
    return static_cast<COMPONENT*>(iter->second.get());
  }

  template <typename COMPONENT>
  requires std::derived_from<COMPONENT, BaseComponent>
  COMPONENT* ancestorComponent() const
  {
    COMPONENT* c = component<COMPONENT>();
    if (!c && parentEntity) {
      return parentEntity->ancestorComponent<COMPONENT>();
    }
    return c;
  }

  template <typename COMPONENT>
  requires std::derived_from<COMPONENT, BaseComponent>
  void removeComponent()
  {
    auto iter = rawComponents.find(std::type_index(typeid(COMPONENT)));
    if (iter != rawComponents.end())
      rawComponents.erase(iter);
  }

  virtual void start(Scene* scene);
  virtual void update(float deltaTime);

  bool isDisabled() const;
  void setDisabled(bool disable);

  Handle parent() const;
  void setParent(Entity* p);

  Transform transform;

private:
  friend class BaseComponent;

  std::map<std::type_index, std::unique_ptr<BaseComponent>> rawComponents;
  HandleOwner<Entity> handleOwner;
  Handle parentEntity;
  bool disabled;
};

template <typename CRTP>
void BaseComponent::addToEntity()
{
  if (!entity)
    return;

  auto [iter, ok] = entity->rawComponents.try_emplace(typeIndex, static_cast<CRTP*>(this));
  if (!ok) {
    // replace an existing component of the same type on the entity
    if (iter->second.get() == this) {
      // somehow double-added -- shouldn't be possible, but do nothing instead of crashing
      return;
    }
    // Explicitly release before resetting so ~BaseComponent doesn't invalidate the iterator
    BaseComponent* old = iter->second.release();
    iter->second.reset(this);
    delete old;
  }
}

#endif
