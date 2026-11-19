#ifndef PIP_GEOMEfloatRY_H
#define PIP_GEOMEfloatRY_H

#include "matrix.h"
#include <iostream>

namespace Pip {

struct PointF
{
  PointF() = default;
  PointF(float x, float y) : x(x), y(y) {}
  PointF(const PointF&) = default;
  PointF(PointF&&) = default;

  PointF& operator=(const PointF&) = default;
  PointF& operator=(PointF&&) = default;

  union
  {
    float point[2];
    struct {
      float x;
      float y;
    };
  };
};

struct RectF
{
  RectF();
  RectF(float x, float y, float w, float h);
  RectF(const PointF& topLeft, const PointF& bottomRight);
  RectF(const RectF&) = default;
  RectF(RectF&&) = default;

  RectF& operator=(const RectF&) = default;
  RectF& operator=(RectF&&) = default;

  Pip::PointF center() const;
  bool contains(const PointF& pos) const;

  union
  {
    float bounds[4];
    struct {
      float x;
      float y;
      float width;
      float height;
    };
  };
};

struct AABB
{
  AABB();
  AABB(float x, float y, float z, float w, float h, float d);
  AABB(const Vector3& v0, const Vector3& v1);
  AABB(const AABB&) = default;
  AABB(AABB&&) = default;

  AABB& operator=(const AABB&) = default;
  AABB& operator=(AABB&&) = default;

  Vector3 center() const;
  bool contains(const Vector3& pos) const;

  union
  {
    float bounds[6];
    struct {
      float x;
      float y;
      float z;
      float width;
      float height;
      float depth;
    };
  };
};

struct Ray
{
  Ray() = default;
  Ray(const Vector3& origin, const Vector3& direction);
  Ray(const Vector4& origin, const Vector4& direction);
  Ray(const Ray&) = default;
  Ray(Ray&&) = default;

  Ray& operator=(const Ray&) = default;
  Ray& operator=(Ray&&) = default;

  Vector3 origin;
  Vector3 direction;
};

std::ostream& operator<<(std::ostream&, const PointF&);
std::ostream& operator<<(std::ostream&, const Ray&);

}

#endif
