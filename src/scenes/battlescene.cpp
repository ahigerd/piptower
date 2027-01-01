#include "battlescene.h"
#include "entities/battlefield.h"
#include "entities/dicehand.h"
#include "entities/diesper.h"

static BattleScene* BattleScene_instance = nullptr;

BattleScene* BattleScene::instance()
{
  return BattleScene_instance;
}

BattleScene::BattleScene()
{
  BattleScene_instance = this;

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
  BattleScene_instance = nullptr;
}
