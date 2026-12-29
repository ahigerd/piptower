#ifndef PIP_SIMPLEXNOISE_H
#define PIP_SIMPLEXNOISE_H

#include "matrix.h"
#include "texturebuffer.h"

class SimplexNoise
{
public:
  static std::uint32_t spatialRandom(int x, int y, int z, std::uint32_t seed);
  static float valueAt(const Vector3& pos, std::uint32_t seed, float scale);

  SimplexNoise(std::uint32_t seed, int octaves = 1, float scale = 32.f, float depth = 7000.f);

  float valueAt(const Vector3& pos, std::uint32_t seedMod = 0) const;
  inline float valueAt(const Vector2& pos, std::uint32_t seedMod = 0) const { return valueAt({{ pos.x(), pos.y(), 0 }}, seedMod); }

  TextureBuffer generate(int width, int height, float zValue = 0) const;
  TextureBuffer generateNormal(int width, int height, float zValue = 0, float strength = 1) const;

  std::uint32_t seed;
  int octaves;
  float scale;
  float depth;
};

#endif
