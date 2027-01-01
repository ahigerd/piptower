#ifndef PIP_MAP_H
#define PIP_MAP_H

#include "ecs/entity.h"
#include "texturebuffer.h"
#include <memory>
#include <vector>

class MeshRenderer;

class Map
{
public:
  enum BlockType {
    Solid,
    EdgeH,
    EdgeV,
    Corner,
    Inner,
    Open,
  };

  Map();
  ~Map();

  bool isWalkable(int x, int y) const;

  void populate(Scene* scene);
  Vector3 startPos() const;

private:
  struct SubBlock {
    std::unique_ptr<Entity> entity;
    std::unique_ptr<MeshRenderer> mr;
    BlockType type = BlockType::Open;
  };

  struct Block {
    SubBlock sub[4];
    bool walkable;
  };

  void refine();

  TextureBuffer noiseMap;
  std::vector<Block> data;
  std::unique_ptr<Entity> groundPlane;
  std::unique_ptr<MeshRenderer> groundRenderer;

  int width;
  int height;
};

#endif
