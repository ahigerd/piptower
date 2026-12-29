#include "simplexnoise.h"
#include <algorithm>

static const Vector3 gradients[] = {
  {{ +1, +1, .0 }},
  {{ -1, +1, .0 }},
  {{ +1, -1, .0 }},
  {{ -1, -1, .0 }},
  {{ +1, .0, +1 }},
  {{ -1, .0, +1 }},
  {{ +1, .0, -1 }},
  {{ -1, .0, -1 }},
  {{ .0, +1, +1 }},
  {{ .0, -1, +1 }},
  {{ .0, +1, -1 }},
  {{ .0, -1, -1 }},
};

std::uint32_t SimplexNoise::spatialRandom(int x, int y, int z, std::uint32_t seed)
{
  // based on Jenkins96 hash
  std::uint32_t a = 0x9e3779b9UL + x - (z << 8);
  std::uint32_t b = 0x9e3779b9UL + y + (z << 8);
  std::uint32_t c = seed;

  a -= b; a -= c; a ^= (c>>13);
  b -= c; b -= a; b ^= (a<<8);
  c -= a; c -= b; c ^= (b>>13);
  a -= b; a -= c; a ^= (c>>12);
  b -= c; b -= a; b ^= (a<<16);
  c -= a; c -= b; c ^= (b>>5);
  a -= b; a -= c; a ^= (c>>3);
  b -= c; b -= a; b ^= (a<<10);
  c -= a; c -= b; c ^= (b>>15);

  c += 12;

  a -= b; a -= c; a ^= (c>>13);
  b -= c; b -= a; b ^= (a<<8);
  c -= a; c -= b; c ^= (b>>13);
  a -= b; a -= c; a ^= (c>>12);
  b -= c; b -= a; b ^= (a<<16);
  c -= a; c -= b; c ^= (b>>5);
  a -= b; a -= c; a ^= (c>>3);
  b -= c; b -= a; b ^= (a<<10);
  c -= a; c -= b; c ^= (b>>15);

  c = c & 0xFFFFFFFFUL;
  return (c == 0xFFFFFFFFUL) ? 0 : c;
}

static float simplexCorner(const Vector3& vec, const Vector3& gradient)
{
  float t = 0.5f - vec.dot(vec);

  if (t <= 0)
    return 0;

  t *= t;
  t *= t;
  return t * vec.dot(gradient);
}

float SimplexNoise::valueAt(const Vector3& pos, std::uint32_t seed, float scale)
{
  Vector3 p = pos * (1.f / scale);

  float skew = (p.x() + p.y() + p.z()) / 3.0f;
  int i0 = int(std::floor(p.x() + skew));
  int j0 = int(std::floor(p.y() + skew));
  int k0 = int(std::floor(p.z() + skew));
  float t = (i0 + j0 + k0) / 6.0f;

  Vector3 origin({{ i0 - t, j0 - t, k0 - t }});
  Vector3 p0 = p - origin;

  int xy = p0.x() >= p0.y();
  int yz = p0.y() >= p0.z();
  int zx = p0.z() >= p0.x();
  int i1 = (xy & !zx);
  int j1 = (yz & !xy);
  int k1 = (zx & !yz);
  int i2 = (xy | !zx);
  int j2 = (yz | !xy);
  int k2 = (zx | !yz);

  Vector3 p1({{ 1/6.f - i1, 1/6.f - j1, 1/6.f - k1 }});
  p1 += p0;
  Vector3 p2({{ 1/3.f - i2, 1/3.f - j2, 1/3.f - k2 }});
  p2 += p0;
  Vector3 p3({{ -.5f, -.5f, -.5f }});
  p3 += p0;

  std::uint32_t g0 = spatialRandom(i0, j0, k0, seed) % 12;
  std::uint32_t g1 = spatialRandom(i0 + i1, j0 + j1, k0 + k1, seed) % 12;
  std::uint32_t g2 = spatialRandom(i0 + i2, j0 + j2, k0 + k2, seed) % 12;
  std::uint32_t g3 = spatialRandom(i0 + 1, j0 + 1, k0 + 1, seed) % 12;

  return 32.f * (
    simplexCorner(p0, gradients[g0]) +
    simplexCorner(p1, gradients[g1]) +
    simplexCorner(p2, gradients[g2]) +
    simplexCorner(p3, gradients[g3])
  );
}

SimplexNoise::SimplexNoise(std::uint32_t seed, int octaves, float scale, float depth)
: seed(seed), octaves(octaves), scale(scale), depth(depth)
{
  // initializers only
}

float SimplexNoise::valueAt(const Vector3& pos, std::uint32_t seedMod) const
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
      buf.setPixel(
        pos.x(),
        pos.y(),
        std::clamp(int(r * 255), 0, 255),
        std::clamp(int(g * 255), 0, 255),
        std::clamp(int(b * 255), 0, 255)
      );
    }
  }
  return buf;
}
