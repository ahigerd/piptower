#include "dicehand.h"
#include "dieentity.h"
#include "pipsystem.h"
#include "scene.h"
#include <map>

DiceHand::DiceHand(Scene* scene)
: hud(this), scene(scene), rollTimer(-1), rolled(6), diceReady(false)
{
  scene->add(this);
  createDice(5);
  hud.setAnchor(HUDElement::Southwest);
}

void DiceHand::createDice(int num)
{
  dice.clear();
  float x0 = (num - 1) * -1.5f;
  for (int i = 0; i < num; i++) {
    DieEntity* die = new DieEntity(i);
    die->transform.position.x() = x0 + 3.0f * i;
    die->transform.position.y() = 2.0f;
    scene->add(die);
    dice.emplace_back(die);
  }
}

void DiceHand::onBoundsChanged(const Pip::RectF& bounds)
{
  float w = PIP->width();
  float h = PIP->height();
  hud.resize(w * .15f, h * .15f);
}

void DiceHand::onUpdate(float deltaTime)
{
  //if (diceReady)
  //  return;

  if (rolled == dice.size() - 1) {
    for (auto& die : dice) {
      if (!die->value()) {
        if (diceReady) {
          for (auto& die : dice) {
            die->setCombo(0, 0, false);
          }
        }
        diceReady = false;
        return;
      }
    }
    if (!diceReady) {
      diceReady = true;
      checkCombos();
    }
  } else if (rollTimer >= 0) {
    if (deltaTime > 1.0f/60.0f)
      deltaTime = 1.0f/60.0f;
    rollTimer += deltaTime * 5;
    if (int(rollTimer) > rolled) {
      rolled = int(rollTimer);
      dice[rolled]->roll(dice[rolled]->transform.position + Vector3({{ 0, -1, -5 }}));
      if (rolled == dice.size() - 1) {
        rollTimer = -1;
        diceReady = false;
      }
    }
  }
}

void DiceHand::onHUDRender(Scene*)
{
  hud.setFillStyle(nvgRGB(192, 192, 192));
  Pip::Path path;
  path.rect(hud.windowBounds());
  path.apply(Pip::PointF());
  hud.fill();
}

void DiceHand::mouseDownEvent(Pip::MouseEvent* event)
{
  if (rollTimer < 0) {
    if (rolled >= int(dice.size()) || rolled == -1) {
      rollTimer = 0;
      rolled = -1;
    } else {
      for (auto& die : dice) {
        die->recall();
      }
      rolled = -1;
    }
  }
}

void DiceHand::checkCombos()
{
  std::map<int, int> counts;
  int min = std::numeric_limits<int>::max();
  int max = 0;
  for (auto& die : dice) {
    int v = die->value();
    counts[v]++;
    if (v < min)
      min = v;
    if (v > max)
      max = v;
  }
  if (max - min == 4) {
    bool isStraight = true;
    for (int i = min; i <= max; i++) {
      if (!counts[i]) {
        isStraight = false;
        break;
      }
    }
    if (isStraight) {
      int i = 0;
      for (auto& die : dice) {
        die->setCombo(5, i++, false);
      }
      return;
    }
  }
  bool foundCombo = false;
  for (auto [k, v] : counts) {
    if (v > 1) {
      int i = 0;
      for (auto& die : dice) {
        if (die->value() == k)
          die->setCombo(v, i++, foundCombo);
      }
      foundCombo = true;
    }
  }
}
