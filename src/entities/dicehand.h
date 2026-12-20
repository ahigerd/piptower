#ifndef PIP_DICEHAND_H
#define PIP_DICEHAND_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "entities/dieentity.h"
#include "mousebuttonlistener.h"
#include <memory>
#include <vector>

class Scene;

class DiceHand : public Entity, public MouseButtonListener
{
public:
  DiceHand(Scene* scene);

  void createDice(int num);

  std::vector<std::unique_ptr<DieEntity>> dice;

  void onHUDRender(Scene*);
  void onUpdate(float deltaTime) override;
  void onBoundsChanged(const Pip::RectF& bounds);
  void mouseDownEvent(Pip::MouseEvent* event) override;

private:
  void checkCombos();

  HUDElement hud;
  Scene* scene;
  float rollTimer;
  int rolled;
  bool diceReady;
};

#endif
