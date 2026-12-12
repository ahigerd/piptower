#ifndef PIP_DIEENTITY_H
#define PIP_DIEENTITY_H

#include "diebase.h"

class DieEntity : public DieBase
{
public:
  DieEntity(int dieIndex);

  void onUpdate(float deltaTime) override;

  void mouseDownEvent(Pip::MouseEvent* event) override;
  void mouseUpEvent(Pip::MouseEvent* event) override;

  void setCombo(int power, int index, bool isSecond);

protected:
  void reset() override;

private:
  int dieIndex;
  float recallTime;

  float glowTime;
  int comboPower;
  int comboIndex;
  bool isSecondCombo;
};

#endif
