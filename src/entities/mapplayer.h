#ifndef PIP_MAPPLAYER_H
#define PIP_MAPPLAYER_H

#include "ecs/entity.h"
#include "ecs/rig.h"
#include "keyboardlistener.h"

class Map;

class MapPlayer : public Entity, public KeyboardListener
{
public:
  MapPlayer(Map* map);

  void keyPressEvent(Pip::KeyEvent* event) override;
  void keyReleaseEvent(Pip::KeyEvent* event) override;

  void onUpdate(float deltaTime) override;
  void onTweenComplete(const std::string& pose);

  Rig rig;

  float dx, dy, speed;
  float turnTime, turnAngle;
  Vector4 turnStart;
  Map* map;

private:
  bool checkMove(float dx, float dy) const;
};

#endif
