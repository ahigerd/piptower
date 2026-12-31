#include "mapscene.h"
#include "pipsystem.h"
#include "glshader.h"
#include "ecs/meshrenderer.h"
#include "entities/mapplayer.h"
#include "entities/noiseplane.h"
#include <utility>

MapScene::MapScene()
//: noise(1, 3, 12)
{
  lightDirection = {{ -0.5, 1.5, 1 }};
  lightDirection.normalize();

  player.reset(new MapPlayer);
  player->transform.position.z() = -7;
  add(player.get());
  PIP->pushKeyboard(player.get());

  plane.reset(new NoisePlane);
  add(plane.get());

  camera.position.x() = 0;
  camera.position.y() = 10;
  camera.position.z() = -0;
  camera.setEulerAngles(M_PI / -2, 0, 0);

  static bool map[5][5] = {
    { 1, 1, 1, 1, 1 },
    { 1, 1, 1, 0, 1 },
    { 1, 0, 1, 0, 1 },
    { 1, 0, 0, 0, 1 },
    { 1, 1, 1, 1, 1 },
  };

  auto mapAt = [=](int x, int y) {
    if (x < 0 || y < 0 || x >= 5 || y >= 5)
      return false;
    return map[y][x];
  };

  enum BlockType {
    Solid,
    EdgeH,
    EdgeV,
    Corner,
    Inner,
  };

  auto blockType = [](bool v, bool h) {
    if (!h && !v)
      return Corner;
    else if (!v)
      return EdgeH;
    else if (!h)
      return EdgeV;
    else
      return Solid;
  };

  static Mesh* const blockMesh[] = {
    Mesh::loadCached("res/block.obj"),
    Mesh::loadCached("res/block-edge.obj"),
    Mesh::loadCached("res/block-edge.obj"),
    Mesh::loadCached("res/block-outer.obj"),
    Mesh::loadCached("res/block-inner.obj"),
  };

  GLShader* shader = GLShader::loadCached("noise");

  for (int y = 0; y < 5; y++) {
    for (int x = 0; x < 5; x++) {
      bool tile = mapAt(x, y);
      if (!tile) {
        continue;
      }
      bool n = mapAt(x, y - 1);
      bool e = mapAt(x + 1, y);
      bool s = mapAt(x, y + 1);
      bool w = mapAt(x - 1, y);
      BlockType bts[] = { blockType(n, e), blockType(n, w), blockType(s, w), blockType(s, e) };
      static const float xs[] = { 2, 0, 0, 2 };
      static const float ys[] = { 0, 0, 2, 2 };
      static const std::pair<float, float> cs[] = { { 1, -1 }, { -1, -1 }, { -1, 1 }, { 1, 1 } };
      for (int i = 0; i < 4; i++) {
        if (bts[i] == Solid) {
          bool c = mapAt(x + cs[i].first, y + cs[i].second);
          if (!c)
            bts[i] = Inner;
        }
        Block block;
        block.entity.reset(new Entity);
        block.mr.reset(new MeshRenderer(block.entity.get()));
        block.mr->mesh = blockMesh[bts[i]];
        block.mr->shader = shader;
        block.entity->transform.position.x() = x * 4 + xs[i] - 9;
        block.entity->transform.position.z() = y * 4 + ys[i] - 19;
        int r = 0;
        if (bts[i] == Corner || bts[i] == Inner) {
          r = i;
        } else if (bts[i] == EdgeH) {
          r = ys[i] + 1;
        } else if (bts[i] == EdgeV) {
          r = 2 - xs[i];
        }
        block.entity->transform.orientation = Transform::fromEulerAngles(0, M_PI * 0.5f * r, 0);
        add(block.entity.get());
        blocks.push_back(std::move(block));
      }
    }
  }
}

MapScene::~MapScene()
{
  // default destructor
}

Matrix4 MapScene::cameraMatrix(float nearWidth, float nearHeight) const
{
  float depth = 100 - 1;
  float shear = (2.0f / nearHeight) * 0.75f;
  return Matrix4({
    { 2.0f / nearWidth, 0,      0, 0 },
    { 0, 2.0f / nearHeight * .75f,     0, 0 },
    { 0, shear,            -2.0f / depth, 0 },
    { 0, 0,                 (100 + 1) / -depth, 1 },
  });
}
