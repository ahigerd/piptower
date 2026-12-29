#ifndef PIP_SIMPLEXNOISE_H
#define PIP_SIMPLEXNOISE_H

#include "matrix.h"
#include "texturebuffer.h"

class SimplexNoise
{
public:
  static std::uint64_t spatialRandom(std::uint32_t x, std::uint32_t y, std::uint32_t z, std::uint32_t w, std::uint64_t seed);
  template <int DIM>
  static float valueAt(const Matrix<1, DIM>& pos, std::uint32_t seed, float scale);

  SimplexNoise(std::uint32_t seed, int octaves = 1, float scale = 32.f, float depth = 7000.f);

  template <int DIM>
  float valueAt(const Matrix<1, DIM>& pos, std::uint32_t seedMod = 0) const;

  float tiledAt(const Vector2& pos, float width, float height, float zOffset = 0, std::uint32_t seedMod = 0) const;

  TextureBuffer generate(int width, int height, float zValue = 0) const;
  TextureBuffer generateNormal(int width, int height, float zValue = 0, float strength = 1) const;
  TextureBuffer generateNormalTiled(int width, int height, float zValue = 0, float strength = 1) const;

  std::uint32_t seed;
  int octaves;
  float scale;
  float depth;
};

extern template float SimplexNoise::valueAt<2>(const Vector2& pos, std::uint32_t seed, float scale);
extern template float SimplexNoise::valueAt<3>(const Vector3& pos, std::uint32_t seed, float scale);
extern template float SimplexNoise::valueAt<4>(const Vector4& pos, std::uint32_t seed, float scale);

extern template float SimplexNoise::valueAt<2>(const Vector2& pos, std::uint32_t seedMod) const;
extern template float SimplexNoise::valueAt<3>(const Vector3& pos, std::uint32_t seedMod) const;
extern template float SimplexNoise::valueAt<4>(const Vector4& pos, std::uint32_t seedMod) const;

#endif
