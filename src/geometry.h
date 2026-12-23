#ifndef PIP_GEOMETRY_H
#define PIP_GEOMETRY_H

#include "matrix.h"
#include <iostream>
#include <tuple>

namespace Pip {

struct PointF
{
  PointF() = default;
  PointF(float x, float y) : x(x), y(y) {}
  PointF(const PointF&) = default;
  PointF(PointF&&) = default;

  PointF& operator=(const PointF&) = default;
  PointF& operator=(PointF&&) = default;

  float distanceTo(const PointF& other) const;

  // structured bindings
  template <std::size_t I>
  float& get() requires (0 <= I && I < 2) { return point[I]; }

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

  bool operator==(const RectF& other);

  explicit operator bool() const;

  void unite(const RectF& other);

  Pip::PointF center() const;
  bool contains(const PointF& pos) const;

  // structured bindings
  template <std::size_t I>
  float& get() requires (0 <= I && I < 4) { return bounds[I]; }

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

  explicit operator bool() const;

  void unite(const AABB& other);

  Vector3 center() const;
  Vector3 extents() const;
  bool contains(const Vector3& pos) const;

  // structured bindings
  template <std::size_t I>
  float& get() requires (0 <= I && I < 6) { return bounds[I]; }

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
  struct Hit
  {
    Hit();
    Hit(float, const Vector3&);
    Hit(const Hit&) = default;
    Hit(Hit&&) = default;

    Hit& operator=(const Hit&) = default;
    Hit& operator=(Hit&&) = default;

    float distance;
    Vector3 point;

    explicit operator bool() const { return distance >= 0; }
  };

  Ray() = default;
  Ray(const Vector3& origin, const Vector3& direction);
  Ray(const Vector4& origin, const Vector4& direction);
  Ray(const Ray&) = default;
  Ray(Ray&&) = default;

  Ray& operator=(const Ray&) = default;
  Ray& operator=(Ray&&) = default;

  // note: winding order matters
  Ray::Hit raycast(const Vector3& v0, const Vector3& v1, const Vector3& v2) const;
  Vector3 pointAt(float t) const;

  Vector3 origin;
  Vector3 direction;

};

std::ostream& operator<<(std::ostream&, const PointF&);
std::ostream& operator<<(std::ostream&, const RectF&);
std::ostream& operator<<(std::ostream&, const AABB&);
std::ostream& operator<<(std::ostream&, const Ray&);

float toDegrees(float rad);
float toRadians(float deg);

}

// Structured binding helpers
namespace std {
template <>
struct tuple_size<Pip::PointF> : std::integral_constant<std::size_t, 2> {};
template <>
struct tuple_size<Pip::RectF> : std::integral_constant<std::size_t, 4> {};
template <>
struct tuple_size<Pip::AABB> : std::integral_constant<std::size_t, 6> {};

template <std::size_t I>
struct tuple_element<I, Pip::PointF> { using type = float; };
template <std::size_t I>
struct tuple_element<I, Pip::RectF> { using type = float; };
template <std::size_t I>
struct tuple_element<I, Pip::AABB> { using type = float; };
}


#endif
