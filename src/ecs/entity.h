#ifndef PIP_ENTITY_H
#define PIP_ENTITY_H

#include "handle.h"
#include "alist.h"
#include "geometry.h"
#include "transform.h"
#include <cassert>
#include <concepts>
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

  virtual void onStart(Scene* scene);
  virtual void onUpdate(float deltaTime);

private:
  friend class Entity;
  std::type_index typeIndex;
  bool isSelfHosted;
};

template <typename CRTP>
class Component : public BaseComponent
{
protected:
  Component(Entity* entity) : BaseComponent(entity, typeid(CRTP)), handleOwner(static_cast<CRTP*>(this)) { addToEntity<CRTP>(); }

  HandleOwner<CRTP> handleOwner;

public:
  using Handle = HandleOwner<CRTP>::Handle;

  Handle handle() { return handleOwner.get(); }
};

class Entity
{
public:
  using Handle = HandleOwner<Entity>::Handle;

  Entity();
  virtual ~Entity();

  void deleteLater();

  template <typename COMPONENT>
  requires std::derived_from<COMPONENT, BaseComponent>
  COMPONENT* component() const
  {
    auto iter = rawComponents.find(std::type_index(typeid(COMPONENT)));
    if (iter == rawComponents.end())
      return nullptr;
    return static_cast<COMPONENT*>(iter->second);
  }

  template <typename COMPONENT>
  requires std::derived_from<COMPONENT, BaseComponent>
  COMPONENT* ancestorComponent() const
  {
    COMPONENT* c = component<COMPONENT>();
    if (!c && m_parent) {
      return m_parent->ancestorComponent<COMPONENT>();
    }
    return c;
  }

  template <typename T>
  T* dynamicAncestor(Entity** out_entity = nullptr)
  {
    T* t = dynamic_cast<T*>(this);
    if (t) {
      if (out_entity)
        *out_entity = this;
      return t;
    }
    if (m_parent)
      return m_parent->dynamicAncestor<T>(out_entity);
    return nullptr;
  }

  template <typename T>
  const T* dynamicAncestor(const Entity** out_entity = nullptr) const
  {
    const T* t = dynamic_cast<const T*>(this);
    if (t) {
      if (out_entity)
        *out_entity = this;
      return t;
    }
    if (m_parent)
      return m_parent->dynamicAncestor<T>(out_entity);
    return nullptr;
  }

  void start(Scene* scene);
  virtual void onStart(Scene* scene);
  void update(float deltaTime);
  virtual void onUpdate(float deltaTime);

  bool isDisabled() const;
  void setDisabled(bool disable);

  Handle handle();
  Handle parent() const;
  // disambiguator for HUDEntity
  inline Handle parentEntity() const { return parent(); }
  virtual void setParent(Entity* p);
  inline const std::vector<Entity*>& children() const { return childEntities; }

  Transform transform;

  virtual Pip::RectF screenRect() const;
  inline Scene* scene() const { return currentScene; }

private:
  friend class BaseComponent;

  void addChild(Entity* child);
  void removeChild(Entity* child);
  void startComponents();

  AList<std::type_index, BaseComponent*> rawComponents;
  std::vector<BaseComponent*> unstartedComponents;
  std::vector<Entity*> childEntities;
  HandleOwner<Entity> handleOwner;
  Handle m_parent;
  Scene* currentScene;
  bool disabled;
};

template <typename CRTP>
void BaseComponent::addToEntity()
{
  if (!entity)
    return;

  assert(!entity->rawComponents.contains(typeIndex));
  entity->rawComponents.emplace(typeIndex, static_cast<CRTP*>(this));
  entity->unstartedComponents.push_back(this);
}

#endif
