#include "simplexnoise.h"
#include <algorithm>
#include <bit>
#include <cmath>

template <int DIM>
struct Gradients {};

template <>
struct Gradients<2> {
  static constexpr int modulo = 8;
  static constexpr float normalize = 70.0f;
  static constexpr float kernel = 0.5f;
  static const Vector2 gradients[8];
};

const Vector2 Gradients<2>::gradients[8] = {
  {{ +1, +1 }}, {{ -1, +1 }},
  {{ +1, -1 }}, {{ -1, -1 }},
  {{ +1, .0 }}, {{ -1, .0 }},
  {{ .0, +1 }}, {{ .0, -1 }},
};

template <>
struct Gradients<3> {
  static constexpr int modulo = 12;
  static constexpr float normalize = 32;
  static constexpr float kernel = 0.5f;
  static const Vector3 gradients[12];
};

const Vector3 Gradients<3>::gradients[12] = {
  {{ +1, +1, .0 }}, {{ -1, +1, .0 }}, {{ +1, -1, .0 }},
  {{ -1, -1, .0 }}, {{ +1, .0, +1 }}, {{ -1, .0, +1 }},
  {{ +1, .0, -1 }}, {{ -1, .0, -1 }}, {{ .0, +1, +1 }},
  {{ .0, -1, +1 }}, {{ .0, +1, -1 }}, {{ .0, -1, -1 }},
};

template <>
struct Gradients<4> {
  static constexpr int modulo = 32;
  static constexpr float normalize = 62;
  static constexpr float kernel = 0.5f;
  static const Vector4 gradients[32];
};

const Vector4 Gradients<4>::gradients[32] = {
  {{ .0, +1, +1, +1 }}, {{ .0, +1, +1, -1 }}, {{ .0, +1, -1, +1 }}, {{ .0, +1, -1, -1 }},
  {{ .0, -1, +1, +1 }}, {{ .0, -1, +1, -1 }}, {{ .0, -1, -1, +1 }}, {{ .0, -1, -1, -1 }},
  {{ +1, .0, +1, +1 }}, {{ +1, .0, +1, -1 }}, {{ +1, .0, -1, +1 }}, {{ +1, .0, -1, -1 }},
  {{ -1, .0, +1, +1 }}, {{ -1, .0, +1, -1 }}, {{ -1, .0, -1, +1 }}, {{ -1, .0, -1, -1 }},
  {{ +1, +1, .0, +1 }}, {{ +1, +1, .0, -1 }}, {{ +1, -1, .0, +1 }}, {{ +1, -1, .0, -1 }},
  {{ -1, +1, .0, +1 }}, {{ -1, +1, .0, -1 }}, {{ -1, -1, .0, +1 }}, {{ -1, -1, .0, -1 }},
  {{ +1, +1, +1, .0 }}, {{ +1, +1, -1, .0 }}, {{ +1, -1, +1, .0 }}, {{ +1, -1, -1, .0 }},
  {{ -1, +1, +1, .0 }}, {{ -1, +1, -1, .0 }}, {{ -1, -1, +1, .0 }}, {{ -1, -1, -1, .0 }},
};

std::uint64_t SimplexNoise::spatialRandom(std::uint32_t x, std::uint32_t y, std::uint32_t z, std::uint32_t w, std::uint64_t seed)
{
  // Derived from xxh3's 9- to 16-byte behavior specification
  constexpr std::uint64_t secretLo = 0x6782737bea4239b9ULL;
  constexpr std::uint64_t secretHi = 0xaf56bc3b0996523aULL;
  constexpr std::uint64_t primeMX1 = 0x165667919E3779F9ULL;

  std::uint64_t lo = secretLo + seed;
  std::uint64_t hi = secretHi - seed;

  std::uint64_t lo0 = std::uint32_t(lo) ^ x;
  std::uint64_t lo1 = (lo >> 32) ^ y;
  std::uint64_t hi0 = std::uint32_t(hi) ^ z;
  std::uint64_t hi1 = (hi >> 32) ^ w;

  std::uint64_t m0 = lo0 * hi0;
  std::uint64_t m1 = lo0 * hi1;
  std::uint64_t m2 = lo1 * hi0;
  std::uint64_t m3 = lo1 * hi1;
  std::uint64_t carry = (m0 >> 32) + std::uint32_t(m1) + std::uint32_t(m2);
  std::uint64_t mlo = std::uint32_t(m0) | (carry << 32);
  std::uint64_t mhi = m3 + (m1 >> 32) + (m2 >> 32) + (carry >> 32);

  std::uint64_t val = 16 + std::byteswap(lo) + hi + (mlo ^ mhi);
  val = val ^ (val >> 37);
  val = val * primeMX1;
  val = val ^ (val >> 32);
  return val;
}

template <typename VEC>
static float simplexCorner(const VEC& vec, const VEC& gradient)
{
  float t = Gradients<VEC::height>::kernel - vec.dot(vec);

  if (t <= 0)
    return 0;

  t *= t;
  t *= t;
  return t * vec.dot(gradient);
}

template <int DIM>
float SimplexNoise::valueAt(const Matrix<1, DIM>& pos, std::uint32_t seed, float scale)
{
  static const float SKEW = (std::sqrt(DIM + 1) - 1) / DIM;
  static const float UNSKEW = (1 - 1 / std::sqrt(DIM + 1)) / DIM;

  auto p = pos * (1.f / scale);
  float skew = 0;
  for (int i = 0; i < DIM; ++i)
    skew += p[0][i];
  skew *= SKEW;

  int idx[DIM + 1][4] = {};
  float t = 0;
  for (int i = 0; i < DIM; ++i) {
    idx[0][i] = int(std::floor(p[0][i] + skew));
    t += idx[0][i];
  }
  t *= UNSKEW;

  Matrix<1, DIM> p0;
  for (int i = 0; i < DIM; ++i) {
    p0[0][i] = p[0][i] - (idx[0][i] - t);
  }

  int rank[DIM] = {};
  for (int i = 0; i < DIM; ++i) {
    for (int j = 0; j < DIM; ++j) {
      if (i < j) {
        rank[i] += p0[0][i] >= p0[0][j];
      } else if (i > j) {
        rank[i] += p0[0][i] > p0[0][j];
      }
    }
  }
  for (int i = 1; i <= DIM; ++i) {
    for (int j = 0; j < DIM; ++j) {
      idx[i][j] = idx[0][j] + (rank[j] >= (DIM - i));
    }
  }

  std::uint32_t gradIdx[DIM + 1];
  for (int i = 0; i <= DIM; ++i) {
    gradIdx[i] = SimplexNoise::spatialRandom(idx[i][0], idx[i][1], idx[i][2], idx[i][3], seed) % Gradients<DIM>::modulo;
  }

  float result = 0;
  for (int i = 0; i <= DIM; ++i) {
    Matrix<1, DIM> corner = p0;
    if (i > 0) {
      for (int j = 0; j < DIM; ++j) {
        corner[0][j] += UNSKEW * i - idx[i][j] + idx[0][j];
      }
    }
    result += simplexCorner(corner, Gradients<DIM>::gradients[gradIdx[i]]);
  }
  return result * Gradients<DIM>::normalize;
}

SimplexNoise::SimplexNoise(std::uint32_t seed, int octaves, float scale, float depth)
: seed(seed), octaves(octaves), scale(scale), depth(depth)
{
  // initializers only
}

template <int DIM>
float SimplexNoise::valueAt(const Matrix<1, DIM>& pos, std::uint32_t seedMod) const
{
  float result = 0;
  float octaveScale = scale;
  float octaveDepth = depth;
  for (int i = 0; i < octaves; i++) {
    result += valueAt(pos, seed + i ^ seedMod, octaveScale) * octaveDepth;
    octaveScale *= 0.5f;
    octaveDepth *= 0.5f;
  }
  return result;
}

float SimplexNoise::tiledAt(const Vector2& pos, float width, float height, float zOffset, std::uint32_t seedMod) const
{
  float result = 0;
  float octaveScale = scale * M_PI * 2;
  float octaveDepth = depth;

  float u = M_PI * 2 * pos.x() / width;
  float cu = std::cos(u);
  float su = std::sin(u);
  float v = M_PI * 2 * pos.y() / height;
  float cv = std::cos(v);
  float sv = std::sin(v);
  float wScale = width / octaveScale;
  float hScale = height / octaveScale;

  std::uint32_t localSeed = seed ^ seedMod;
  for (int i = 0; i < octaves; i++) {
    Vector4 p({{ wScale * cu + zOffset, wScale * su, hScale * cv + zOffset, hScale * sv }});

    result += valueAt(p, localSeed, 1.0f) * octaveDepth;

    wScale *= 2;
    hScale *= 2;
    octaveDepth *= 0.5f;
    ++localSeed;
  }

  return result;
}

TextureBuffer SimplexNoise::generate(int width, int height, float zValue) const
{
  TextureBuffer buf(width, height, 1);
  Vector3 pos({{ 0, 0, zValue }});
  for (pos.y() = 0; pos.y() < height; ++pos.y()) {
    for (pos.x() = 0; pos.x() < width; ++pos.x()) {
      float v = (valueAt(pos) / depth) + 0.5f;
      buf.setPixel(pos.x(), pos.y(), std::clamp(int(v * 255), 0, 255));
    }
  }
  return buf;
}

TextureBuffer SimplexNoise::generateNormal(int width, int height, float zValue, float strength) const
{
  TextureBuffer buf(width, height, 3);
  Vector3 pos({{ 0, 0, zValue }});
  Vector3 posN({{ 0, 0, zValue }});
  Vector3 posE({{ 0, 0, zValue }});
  Vector3 posS({{ 0, 0, zValue }});
  Vector3 posW({{ 0, 0, zValue }});
  float epsilon = 1/7.f;
  for (pos.y() = 0; pos.y() < height; ++pos.y()) {
    posN.y() = pos.y() + epsilon;
    posE.y() = pos.y();
    posS.y() = pos.y() - epsilon;
    posW.y() = pos.y();
    for (pos.x() = 0; pos.x() < width; ++pos.x()) {
      posN.x() = pos.x();
      posE.x() = pos.x() + epsilon;
      posS.x() = pos.x();
      posW.x() = pos.x() - epsilon;
      float n = valueAt(posN);
      float e = valueAt(posE);
      float s = valueAt(posS);
      float w = valueAt(posW);
      float dx = (e - w) / (epsilon * 2) / depth * strength;
      float dy = (n - s) / (epsilon * 2) / depth * strength;
      Vector3 norm({{ -dx, -dy, 1 }});
      norm.normalize();
      float r = norm.x() * 0.5f + 0.5f;
      float g = norm.y() * 0.5f + 0.5f;
      float b = norm.z() * 0.5f + 0.5f;
      float a = valueAt(pos) / depth * 0.5f + 0.5f;
      buf.setPixel(
        pos.x(),
        pos.y(),
        std::clamp(int(r * 255), 0, 255),
        std::clamp(int(g * 255), 0, 255),
        std::clamp(int(b * 255), 0, 255),
        std::clamp(int(a * 255), 0, 255)
      );
    }
  }
  return buf;
}

TextureBuffer SimplexNoise::generateNormalTiled(int width, int height, float zValue, float strength) const
{
  TextureBuffer buf(width, height, 4);
  Vector2 pos({{ 0, 0 }});
  Vector2 posN({{ 0, 0 }});
  Vector2 posE({{ 0, 0 }});
  Vector2 posS({{ 0, 0 }});
  Vector2 posW({{ 0, 0 }});
  float epsilon = 1/7.f;
  for (pos.y() = 0; pos.y() < height; ++pos.y()) {
    posN.y() = pos.y() + epsilon;
    posE.y() = pos.y();
    posS.y() = pos.y() - epsilon;
    posW.y() = pos.y();
    for (pos.x() = 0; pos.x() < width; ++pos.x()) {
      posN.x() = pos.x();
      posE.x() = pos.x() + epsilon;
      posS.x() = pos.x();
      posW.x() = pos.x() - epsilon;
      float n = tiledAt(posN, width, height, zValue);
      float e = tiledAt(posE, width, height, zValue);
      float s = tiledAt(posS, width, height, zValue);
      float w = tiledAt(posW, width, height, zValue);
      float dx = (e - w) / (epsilon * 2) / depth * strength;
      float dy = (n - s) / (epsilon * 2) / depth * strength;
      Vector3 norm({{ -dx, -dy, 1 }});
      norm.normalize();
      float r = norm.x() * 0.5f + 0.5f;
      float g = norm.y() * 0.5f + 0.5f;
      float b = norm.z() * 0.5f + 0.5f;
      float a = tiledAt(pos, width, height, zValue) / depth * 0.5f + 0.5f;
      buf.setPixel(
        pos.x(),
        pos.y(),
        std::clamp(int(r * 255), 0, 255),
        std::clamp(int(g * 255), 0, 255),
        std::clamp(int(b * 255), 0, 255),
        std::clamp(int(a * 255), 0, 255)
      );
    }
  }
  return buf;
}

template float SimplexNoise::valueAt<2>(const Vector2& pos, std::uint32_t seed, float scale);
template float SimplexNoise::valueAt<3>(const Vector3& pos, std::uint32_t seed, float scale);
template float SimplexNoise::valueAt<4>(const Vector4& pos, std::uint32_t seed, float scale);

template float SimplexNoise::valueAt<2>(const Vector2& pos, std::uint32_t seedMod) const;
template float SimplexNoise::valueAt<3>(const Vector3& pos, std::uint32_t seedMod) const;
template float SimplexNoise::valueAt<4>(const Vector4& pos, std::uint32_t seedMod) const;
