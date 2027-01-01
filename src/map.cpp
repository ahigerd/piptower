#include "map.h"
#include "glshader.h"
#include "mesh.h"
#include "scene.h"
#include "simplexnoise.h"
#include "ecs/entity.h"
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
        BlockType type = fromAdjacency(isWalkable(x, y + q.stepY), isWalkable(x + q.stepX, y));
        if (type == Solid && isWalkable(x + q.stepX, y + q.stepY)) {
          type = Inner;
        }
        block.sub[i] = type;
      }
    }
  }
}

Map::Module::Module()
: entity(new Entity), mr(new MeshRenderer(entity.get()))
{
  // initializers only
}

void Map::Module::init(Scene* scene, GLShader* shader, GLShader* shadow, TextureBuffer* noiseMap, const std::string& path)
{
  mr->mesh = Mesh::loadCached(path);
  mr->shader = shader;
  mr->shadowShader = shadow;
  mr->isBackground = true;
  mr->setUniform("normalMap", noiseMap);
  mr->setUniform("groundWidth", 0.0f);
  mr->setUniform("groundHeight", 0.0f);
  scene->add(entity.get());
}

void Map::populate(Scene* scene)
{
  SimplexNoise noise(::time(0), 3, 32.f);
  noiseMap = noise.generateNormalTiled(256, 256, 0, 4);
  groundMesh.load("res/block.obj");

  mGround.init(scene, GLShader::loadCached("noise"), nullptr, &noiseMap, "res/block.obj");
  mGround.mr->mesh = &groundMesh;
  mGround.mr->setUniform("groundWidth", float(width * 4));
  mGround.mr->setUniform("groundHeight", float(height * 4));

  GLShader* shader = GLShader::loadCached("map-instanced");
  GLShader* shadow = GLShader::loadCached("shadow-instanced");
  mSolid.init(scene, shader, shadow, &noiseMap, "res/block.obj");
  mEdge.init(scene, shader, shadow, &noiseMap, "res/block-edge.obj");
  mInner.init(scene, shader, shadow, &noiseMap, "res/block-inner.obj");
  mOuter.init(scene, shader, shadow, &noiseMap, "res/block-outer.obj");

  Module* modules[] = { &mSolid, &mEdge, &mEdge, &mOuter, &mInner };

  int idx = 0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      Block& block = data[idx++];
      if (block.walkable) {
        continue;
      }
      for (int i = 0; i < 4; i++) {
        const Quadrant& q = quadrants[i];
        BlockType type = block.sub[i];
        Transform t({{ x * 4 + q.x + 1.0f, 0.0f, y * 4 + q.y + 1.0f }});
        Module* mod = modules[type];
        if (type == Map::EdgeV) {
          t.orientation = Transform::fromEulerAngles(0, q.edgeVRot, 0);
        } else if (type == Map::EdgeH) {
          t.orientation = Transform::fromEulerAngles(0, q.edgeHRot, 0);
        } else if (type == Map::Corner || type == Map::Inner) {
          t.orientation = Transform::fromEulerAngles(0, q.cornerRot, 0);
        }
        mod->mr->instanceModels.emplace_back(t.matrix());
        mod->mr->instanceNorms.emplace_back(t.normalMatrix());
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
