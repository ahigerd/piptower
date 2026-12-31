#ifndef PIP_MAPSCENE_H
#define PIP_MAPSCENE_H

#include "scene.h"
#include "simplexnoise.h"
#include "texturebuffer.h"
#include <deque>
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

  struct Block {
    std::unique_ptr<Entity> entity;
    std::unique_ptr<MeshRenderer> mr;
  };

  std::deque<Block> blocks;

  //SimplexNoise noise;
  //TextureBuffer noisemap;

protected:
  Matrix4 cameraMatrix(float nearWidth, float nearHeight) const;
};

#endif
