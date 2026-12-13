#include "dieentity.h"

DieEntity::DieEntity(int dieIndex)
: DieBase("res/die.rig"), dieIndex(dieIndex), recallTime(0), glowTime(0)
{
  reset();
}

void DieEntity::onUpdate(float deltaTime)
{
  if (rollState == Rolled) {
    DieBase::updateOutline(deltaTime);
    if (comboPower > 0) {
      glowTime += deltaTime * 5;
      float threshold = 0.75f + comboPower * 0.25f;
      if (glowTime > threshold) {
        setGlow(threshold + std::sin(glowTime - threshold) * 0.5f, isSecondCombo);
      } else if (glowTime > 0 && comboPower > 0) {
        setGlow(glowTime, isSecondCombo);
      } else {
        setGlow(0);
      }
    }
    return;
  }
  DieBase::onUpdate(deltaTime);
}

void DieEntity::mouseDownEvent(Pip::MouseEvent* event)
{
  if (dieIndex < 0)
    return;
  if (rollState == Idle)
    roll(transform.position + Vector3({{ 0, -1, -5 }}));
  else if (rollState == Rolled)
    recall();
}

void DieEntity::mouseUpEvent(Pip::MouseEvent*)
{
  // no-op
}

void DieEntity::reset()
{
  comboPower = 0;
  glowTime = 0;
  isSecondCombo = false;
}

void DieEntity::setCombo(int power, int index, bool isSecond)
{
  comboPower = power;
  comboIndex = index;
  isSecondCombo = isSecond;
  glowTime = -index;
  setGlow(0, isSecond);
}
