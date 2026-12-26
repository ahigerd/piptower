#ifndef PIP_MAPSCENE_H
#define PIP_MAPSCENE_H

#include "scene.h"
#include <memory>

class MapPlayer;

class MapScene : public Scene
{
public:
  MapScene();
  virtual ~MapScene();

  std::unique_ptr<MapPlayer> player;
};

#endif
