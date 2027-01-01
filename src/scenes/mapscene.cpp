#include "mapscene.h"
#include "pipsystem.h"
#include "scenes/battlescene.h"
#include "entities/mapplayer.h"
#include "../tools/textbutton.cpp"

MapScene::MapScene()
{
  lightDirection = {{ -0.5, 1.5, 1 }};
  lightDirection.normalize();

  camera.position.x() = 10;
  camera.position.y() = 10;
  camera.position.z() = 20;
  camera.setEulerAngles(M_PI / -2, 0, 0);

  map.populate(this);

  player.reset(new MapPlayer(&map));
  player->transform.orientation = Vector4::identity();
  player->transform.position = map.startPos();
  add(player.get());
  PIP->pushKeyboard(player.get());

  toBattle.reset(new TextButton("Battle!"));
  toBattle->setAnchor(HUDElement::Southwest);
  toBattle->onClicked = []{ PIP->setCurrentScene(BattleScene::instance()); };
  add(toBattle.get());
}

MapScene::~MapScene()
{
  // default destructor
}

Matrix4 MapScene::cameraMatrix(float nearWidth, float nearHeight) const
{
  Matrix4 mtx = Transform::orthographic(nearWidth, nearHeight, 1, 100);
  mtx[1][1] *= 0.75f;
  mtx[2][1] = 0.75f * 2.0f / nearHeight;
  return mtx;
}
