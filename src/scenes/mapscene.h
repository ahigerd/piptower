#ifndef PIP_MAPSCENE_H
#define PIP_MAPSCENE_H

#include "scene.h"
#include "simplexnoise.h"
#include "texturebuffer.h"
#include <memory>

class MapPlayer;
class NoisePlane;

class MapScene : public Scene
{
public:
  MapScene();
  virtual ~MapScene();

  std::unique_ptr<MapPlayer> player;
  std::unique_ptr<NoisePlane> plane;
  //std::vector<std::vector<std::unique_ptr<Entity>>> blocks;

  //SimplexNoise noise;
  //TextureBuffer noisemap;
};

#endif
