#ifndef PIP_BATTLESCENE_H
#define PIP_BATTLESCENE_H

#include "scene.h"
#include <memory>

class Battlefield;
class DiceHand;
class Diesper;

class BattleScene : public Scene
{
public:
  static BattleScene* instance();
  BattleScene();
  virtual ~BattleScene();

  std::unique_ptr<Battlefield> battlefield;
  std::unique_ptr<DiceHand> diceHand;
  std::unique_ptr<Diesper> enemy;
};

#endif
