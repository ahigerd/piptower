#include "battlescene.h"
#include "entities/battlefield.h"
#include "entities/dicehand.h"
#include "entities/diesper.h"

BattleScene::BattleScene()
{
  battlefield.reset(new Battlefield);
  add(battlefield.get());

  diceHand.reset(new DiceHand(this));
  add(diceHand.get());

  enemy.reset(new Diesper);
  add(enemy.get());

  camera.position.x() = -10;
  camera.position.y() = 15;
  camera.position.z() = 0;
  camera.setEulerAngles(M_PI / -4, M_PI / -4, 0);
}

BattleScene::~BattleScene()
{
  // default destructor
}
