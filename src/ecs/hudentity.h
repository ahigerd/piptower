#ifndef PIP_HUDENTITY_H
#define PIP_HUDENTITY_H

#include "entity.h"
#include "hudelement.h"

class HUDEntity;

// A discriminated union to unify parent handling
struct HUDParent
{
  HUDParent() = default;
  HUDParent(HUDElement* e);
  HUDParent(Entity* e);
  HUDParent(HUDEntity* e);
  HUDParent(std::nullptr_t);
  HUDParent(const HUDParent&) = default;
  HUDParent(HUDParent&&) = default;

  Entity* parentEntity = nullptr;
  HUDElement* parentElement = nullptr;
};

class HUDEntity : public Entity, public HUDElement
{
public:
  HUDEntity(const HUDParent& parent = nullptr);
  HUDEntity(const Pip::RectF& bounds, const HUDParent& parent = nullptr);

  void setParent(HUDElement* parent) override;
  void setParent(Entity* parent) override;
  inline void setParent(HUDEntity* parent) { setParent(static_cast<Entity*>(parent)); }
  void setParent(const HUDParent& parent);

  void onStart(Scene* scene) override;
  void onUpdate(float deltaTime) override;
};

#endif
