#include "mapscene.h"
#include "pipsystem.h"
#include "entities/mapplayer.h"

MapScene::MapScene()
{
  lightDirection = {{ -0.5, 1.5, 1 }};
  lightDirection.normalize();

  player.reset(new MapPlayer);
  add(player.get());
  PIP->pushKeyboard(player.get());

  camera.position.x() = 0;
  camera.position.y() = 10;
  camera.position.z() = 15;
  camera.setEulerAngles(M_PI / -8, 0, 0);
}

MapScene::~MapScene()
{
  // default destructor
}
