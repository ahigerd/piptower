#ifndef PIP_MAPSCENE_H
#define PIP_MAPSCENE_H

#include "scene.h"
#include "map.h"
#include <memory>

class MapPlayer;
class NoisePlane;
class TextButton;

class MapScene : public Scene
{
public:
  MapScene();
  virtual ~MapScene();

  std::unique_ptr<MapPlayer> player;

  Map map;

protected:
  Matrix4 cameraMatrix(float nearWidth, float nearHeight) const;

private:
  std::unique_ptr<TextButton> toBattle;
};

#endif
