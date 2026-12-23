#include "geometry.h"
#include <cmath>
#include <format>

namespace Pip {

float PointF::distanceTo(const PointF& other) const
{
  float dx = x - other.x;
  float dy = y - other.y;
  return std::sqrt(dx * dx + dy * dy);
}

RectF::RectF()
: x(0), y(0), width(0), height(0)
{
  // initializers only
}

RectF::RectF(float x, float y, float w, float h)
: x(x), y(y), width(w), height(h)
{
  // initializers only
}

RectF::RectF(const PointF& topLeft, const PointF& bottomRight)
: x(topLeft.x), y(topLeft.y), width(bottomRight.x - x), height(bottomRight.y - y)
{
  if (width < 0)
  {
    x = bottomRight.x;
    width = -width;
  }
  if (height < 0)
  {
    y = bottomRight.y;
    height = -height;
  }
}

RectF::operator bool() const
{
  return width != 0 && height != 0;
}

bool RectF::operator==(const RectF& other)
{
  return x == other.x && y == other.y && width == other.width && height == other.height;
}

void RectF::unite(const RectF& other)
{
  if (!*this) {
    *this = other;
    return;
  } else if (!other) {
    return;
  }
  float x1 = x + width;
  float y1 = y + height;
  float ox1 = other.x + other.width;
  float oy1 = other.y + other.height;
  if (other.x < x)
    x = other.x;
  if (other.y < y)
    y = other.y;
  width = (ox1 > x1 ? ox1 : x1) - x;
  height = (oy1 > y1 ? oy1 : y1) - y;
}

Pip::PointF RectF::center() const
{
  return Pip::PointF(x + width / 2.0f, y + height / 2.0f);
}

bool RectF::contains(const PointF& pos) const
{
  if (pos.x < x || pos.y < y)
    return false;
  return pos.x <= x + width && pos.y <= y + height;
}

AABB::AABB()
: x(0), y(0), z(0), width(0), height(0), depth(0)
{
  // initializers only
}

AABB::AABB(float x, float y, float z, float w, float h, float d)
: x(x), y(y), z(z), width(w), height(h), depth(d)
{
  // initializers only
}

AABB::AABB(const Vector3& v0, const Vector3& v1)
{
  auto [x0, y0, z0] = v0;
  auto [x1, y1, z1] = v1;
  if (x0 > x1)
    std::swap(x0, x1);
  if (y0 > y1)
    std::swap(y0, y1);
  if (z0 > z1)
    std::swap(z0, z1);
  x = x0;
  y = y0;
  z = z0;
  width = x1 - x0;
  height = y1 - y0;
  depth = z1 - z0;
}

AABB::operator bool() const
{
  return width != 0 && height != 0 && depth != 0;
}

void AABB::unite(const AABB& other)
{
  if (!*this) {
    *this = other;
    return;
  } else if (!other) {
    return;
  }
  float x1 = x + width;
  float y1 = y + height;
  float z1 = z + depth;
  float ox1 = other.x + other.width;
  float oy1 = other.y + other.height;
  float oz1 = other.z + other.depth;
  if (other.x < x)
    x = other.x;
  if (other.y < y)
    y = other.y;
  if (other.z < z)
    z = other.z;
  width = (ox1 > x1 ? ox1 : x1) - x;
  height = (oy1 > y1 ? oy1 : y1) - y;
  depth = (oz1 > z1 ? oz1 : z1) - z;
}

Vector3 AABB::center() const
{
  return Vector3({{ x + width * .5f, y + height * .5f, z + depth * .5f }});
}

Vector3 AABB::extents() const
{
  return Vector3({{ width * .5f, height * .5f, depth * .5f }});
}

bool AABB::contains(const Vector3& pos) const
{
  float px = pos.x() - x;
  float py = pos.y() - y;
  float pz = pos.z() - z;

  return px >= 0 && py >= 0 && pz >= 0 && px <= width && py <= height && pz <= depth;
}

Ray::Hit::Hit()
: distance(-1)
{
  // initializers only
}

Ray::Hit::Hit(float d, const Vector3& pt)
: distance(d), point(pt)
{
  // initializers only
}

Ray::Ray(const Vector3& origin, const Vector3& direction)
: origin(origin), direction(direction)
{
  // initializers only
}

Ray::Ray(const Vector4& origin, const Vector4& direction)
: origin(origin.xyz()), direction(direction.xyz())
{
  // initializers only
}

Ray::Hit Ray::raycast(const Vector3& v0, const Vector3& v1, const Vector3& v2) const
{
  // Moller-Trombore intersection algorithm
  Vector3 e1 = v1 - v0;
  Vector3 e2 = v2 - v0;

  Vector3 rxe2 = direction.cross(e2);
  float det = e1.dot(rxe2);
  if (det < 1e-12f) {
    // det = 0 means parallel
    // det = -1 means back face
    return {};
  }

  Vector3 s = origin - v0;
  float u = s.dot(rxe2) / det;
  if (u < 0 || u > 1) {
    // outside of e2
    return {};
  }

  Vector3 sxe1 = s.cross(e1);
  float v = direction.dot(sxe1) / det;
  if (v < 0 || u + v > 1) {
    // outside of e1
    return {};
  }

  float t = e2.dot(sxe1) / det;
  if (t <= 0) {
    // behind ray source
    return {};
  }
  return Hit(t, origin + direction * t);
}

Vector3 Ray::pointAt(float t) const
{
  return origin + direction * t;
}


std::ostream& operator<<(std::ostream& os, const PointF& point)
{
  return os << "(" << point.x << "," << point.y << ")";
}

std::ostream& operator<<(std::ostream& os, const RectF& rect)
{
  return os << std::format("Rect(({},{})+({},{}))", rect.x, rect.y, rect.width, rect.height);
}

std::ostream& operator<<(std::ostream& os, const AABB& aabb)
{
  return os << std::format("AABB(({},{},{})+({},{},{}))", aabb.x, aabb.y, aabb.z, aabb.width, aabb.height, aabb.depth);
}

std::ostream& operator<<(std::ostream& os, const Ray& ray)
{
  return os << std::format("Ray(({},{},{})->({},{},{}))", ray.origin.x(), ray.origin.y(), ray.origin.z(), ray.direction.x(), ray.direction.y(), ray.direction.z());
}

float toDegrees(float rad)
{
  return rad / M_PI * 180.f;
}

float toRadians(float deg)
{
  return deg * M_PI / 180.f;
}

}
