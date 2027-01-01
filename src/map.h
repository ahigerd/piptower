#ifndef PIP_MAP_H
#define PIP_MAP_H

#include "matrix.h"
#include "mesh.h"
#include "texturebuffer.h"
#include <memory>
#include <vector>

class Entity;
class GLShader;
class MeshRenderer;
class Scene;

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
    BlockType sub[4];
    bool walkable;
  };

  struct Module {
    std::unique_ptr<Entity> entity;
    std::unique_ptr<MeshRenderer> mr;

    Module();
    void init(Scene* scene, GLShader* shader, GLShader* shadow, TextureBuffer* noiseMap, const std::string& path);
  };

  void refine();

  TextureBuffer noiseMap;
  std::vector<Block> data;
  Mesh groundMesh;
  Module mGround, mSolid, mEdge, mInner, mOuter;

  int width;
  int height;
};

#endif
