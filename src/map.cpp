#include "map.h"
#include "glshader.h"
#include "mesh.h"
#include "scene.h"
#include "simplexnoise.h"
#include "ecs/meshrenderer.h"
#include <cstdlib>

Map::Map()
: width(5), height(5)
{
  static const bool map[5][5] = {
    1, 1, 1, 1, 1,
    1, 1, 1, 0, 1,
    1, 0, 1, 0, 1,
    1, 0, 0, 0, 1,
    1, 1, 1, 1, 1,
  };
  data.reserve(width * height);
  for (int y = 0; y < 5; y++) {
    for (int x = 0; x < 5; x++) {
      Block block;
      block.walkable = !map[y][x];
      data.push_back(std::move(block));
    }
  }
  refine();
}

Map::~Map()
{
  // default destructor only
}

bool Map::isWalkable(int x, int y) const
{
  if (x < 0 || y < 0 || x >= width || y >= height) {
    return true;
  }
  return data[y * width + x].walkable;
}

namespace {
struct Quadrant {
  std::int8_t x;
  std::int8_t y;
  std::int8_t stepX;
  std::int8_t stepY;
  float edgeHRot;
  float edgeVRot;
  float cornerRot;
};

constexpr float PI2 = M_PI * 0.5f;
constexpr float PI32 = M_PI * 1.5f;

const Quadrant quadrants[] = {
  { 2, 0, +1, -1, PI2,  0,    0 },
  { 0, 0, -1, -1, PI2,  M_PI, PI2 },
  { 0, 2, -1, +1, PI32, M_PI, M_PI },
  { 2, 2, +1, +1, PI32, 0, PI32 },
};

inline Map::BlockType fromAdjacency(bool v, bool h)
{
  constexpr Map::BlockType btFromAdj[] = {
    Map::BlockType::Solid,
    Map::BlockType::EdgeV,
    Map::BlockType::EdgeH,
    Map::BlockType::Corner,
  };
  return btFromAdj[(v << 1) | h];
}
}

void Map::refine()
{
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      Block& block = data[y * width + x];
      if (block.walkable) {
        // leave the block in its default Open state
        continue;
      }
      for (int i = 0; i < 4; i++) {
        const Quadrant& q = quadrants[i];
        SubBlock& sub = block.sub[i];
        sub.type = fromAdjacency(isWalkable(x, y + q.stepY), isWalkable(x + q.stepX, y));
        if (sub.type == Solid && isWalkable(x + q.stepX, y + q.stepY)) {
          sub.type = Inner;
        }
      }
    }
  }
}

void Map::populate(Scene* scene)
{
  static Mesh* const subMesh[] = {
    Mesh::loadCached("res/block.obj"),
    Mesh::loadCached("res/block-edge.obj"),
    Mesh::loadCached("res/block-edge.obj"),
    Mesh::loadCached("res/block-outer.obj"),
    Mesh::loadCached("res/block-inner.obj"),
    nullptr,
  };
  GLShader* shader = GLShader::loadCached("noise");
  SimplexNoise noise(::time(0), 3, 32.f);
  noiseMap = noise.generateNormalTiled(256, 256, 0, 4);

  groundPlane.reset(new Entity);
  groundRenderer.reset(new MeshRenderer(groundPlane.get(), "res/block.obj"));
  groundRenderer->shader = shader;
  groundRenderer->setUniform("groundWidth", float(width * 4));
  groundRenderer->setUniform("groundHeight", float(height * 4));
  scene->add(groundPlane.get());

  int idx = 0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      Block& block = data[idx++];
      if (block.walkable) {
        continue;
      }
      for (int i = 0; i < 4; i++) {
        const Quadrant& q = quadrants[i];
        SubBlock& sub = block.sub[i];
        sub.entity.reset(new Entity);
        sub.entity->transform.position.x() = x * 4 + q.x + 1;
        sub.entity->transform.position.z() = y * 4 + q.y + 1;
        float rot = 0;
        if (sub.type == Map::EdgeV)
          rot = q.edgeVRot;
        else if (sub.type == Map::EdgeH)
          rot = q.edgeHRot;
        else if (sub.type == Map::Corner || sub.type == Map::Inner)
          rot = q.cornerRot;
        sub.entity->transform.orientation = Transform::fromEulerAngles(0, rot, 0);

        sub.mr.reset(new MeshRenderer(sub.entity.get()));
        sub.mr->mesh = subMesh[sub.type];
        sub.mr->shader = shader;
        sub.mr->setUniform("normalMap", &noiseMap);
        sub.mr->setUniform("groundWidth", 0.0f);
        sub.mr->setUniform("groundHeight", 0.0f);
        sub.mr->isBackground = true;
        scene->add(sub.entity.get());
      }
    }
  }
}

Vector3 Map::startPos() const
{
  while (true) {
    int x = std::rand() % width;
    int y = std::rand() % height;
    if (isWalkable(x, y)) {
      return {{ x * 4 + 2.0f, 0.0f, y * 4 + 2.0f }};
    }
  }
}
