#ifndef PIP_DICEHAND_H
#define PIP_DICEHAND_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "ecs/mousebuttonlistener.h"
#include <memory>
#include <vector>

class DieEntity;
class Scene;

class DiceHand : public Entity, public HUDElement, public MouseButtonListener
{
public:
  DiceHand(Scene* scene);

  void createDice(int num);

  std::vector<std::unique_ptr<DieEntity>> dice;

  void update(float deltaTime) override;
  void mouseDownEvent(Pip::MouseEvent* event) override;

protected:
  void onHUDRender(Scene*) override;

private:
  void checkCombos();

  Scene* scene;
  float rollTimer;
  int rolled;
  bool diceReady;
};

#endif
