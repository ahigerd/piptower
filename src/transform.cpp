#include "transform.h"
#include <cmath>

float Transform::lerp(float t, float from, float to)
{
  return from + t * (to - from);
}

Vector4 Transform::fromToRotation(const Vector3& from, const Vector3& to, const Vector3& lockAxis)
{
  float d = from.dot(to);
  if (d >= 0.999999f)
    return Vector4({{ 0.f, 0.f, 0.f, 1.f }});
  if (d <= -0.999999f)
    return Vector4({{ lockAxis.x(), lockAxis.y(), lockAxis.z(), 0.f }});
  Vector3 axis = from.cross(to);
  float s = std::sqrt((1 + d) * 2);
  float sInv = 1.f / s;
  return Vector4({{axis.x() * sInv, axis.y() * sInv, axis.z() * sInv, s * .5f}});
}

Vector4 Transform::fromAxisAngle(const Vector3& axis, float radians)
{
  float halfAngle = radians * 0.5f;
  float s = std::sin(halfAngle);
  Vector3 norm = axis.normalized();
  auto [x, y, z] = norm;
  float w = std::cos(halfAngle);

  return Vector4({{ x * s, y * s, z * s, w }});
}

Vector4 Transform::fromEulerAngles(float pitch, float yaw, float roll)
{
  float cp = std::cos(pitch * 0.5f);
  float sp = std::sin(pitch * 0.5f);
  float cy = std::cos(yaw * 0.5f);
  float sy = std::sin(yaw * 0.5f);
  float cr = std::cos(roll * 0.5f);
  float sr = std::sin(roll * 0.5f);

  return Vector4({{
    cy * sp * cr + sy * cp * sr,
    sy * cp * cr - cy * sp * sr,
    cy * cp * sr - sy * sp * cr,
    cy * cp * cr + sy * sp * sr
  }});
}

Vector3 Transform::toEulerAngles(const Vector4& orientation)
{
  Vector3 result;
  auto [x, y, z, w] = orientation.normalized();

  float x2 = x * x;
  float y2 = y * y;
  float z2 = z * z;
  float s = 2.0f * (w * x - y * z);

  if (s >= 1.f)
    result.x() = M_PI * .5f;
  else if (s <= -1.f)
    result.x() = M_PI * -.5f;
  else
    result.x() = std::asin(s);

  result.y() = std::atan2(2.0f * (w * y + x * z), 1.f - 2.f * (x2 + y2));

  result.z() = std::atan2(2.0f * (w * z + x * y), 1.f - 2.f * (x2 + z2));

  return result;
}

Vector4 Transform::slerp(float t, const Vector4& _from, const Vector4& _to)
{
  Vector4 from = _from.normalized();
  Vector4 to = _to.normalized();

  float cosTheta = from.dot(to);

  if (cosTheta < 0) {
    to *= -1;
    cosTheta = -cosTheta;
  }

  if (cosTheta > 0.9995f) {
    return (from + (to - from) * t).normalized();
  }

  float theta = std::acos(std::clamp(cosTheta, -1.f, 1.f));
  float sinTheta = std::sin(theta);

  from *= std::sin((1 - t) * theta) / sinTheta;
  to *= std::sin(t * theta) / sinTheta;
  return (from + to).normalized();
}


Matrix4 Transform::xRotation(float theta)
{
  float c = std::cos(theta);
  float s = std::sin(theta);
  return Matrix4({
    { 1.f, 0.f, 0.f, 0.f },
    { 0.f, c,   s,   0.f },
    { 0.f, -s,  c,   0.f },
    { 0.f, 0.f, 0.f, 1.f },
  });
}

Matrix4 Transform::yRotation(float theta)
{
  float c = std::cos(theta);
  float s = std::sin(theta);
  return Matrix4({
    { c,   0.f, -s,  0.f },
    { 0.f, 1.f, 0.f, 0.f },
    { s,   0.f, c,   0.f },
    { 0.f, 0.f, 0.f, 1.f },
  });
}

Matrix4 Transform::zRotation(float theta)
{
  float c = std::cos(theta);
  float s = std::sin(theta);
  return Matrix4({
    { c,   s,   0.f, 0.f },
    { -s,  c,   0.f, 0.f },
    { 0.f, 0.f, 1.f, 0.f },
    { 0.f, 0.f, 0.f, 1.f },
  });
}

Matrix4 Transform::translation(float x, float y, float z)
{
  return Matrix4({
    { 1.f, 0.f, 0.f, 0.f },
    { 0.f, 1.f, 0.f, 0.f },
    { 0.f, 0.f, 1.f, 0.f },
    { x,   y,   z,   1.f },
  });
}

Matrix4 Transform::scaling(float x, float y, float z)
{
  return Matrix4({
    { x,   0.f, 0.f, 0.f },
    { 0.f, y,   0.f, 0.f },
    { 0.f, 0.f, z,   0.f },
    { 0.f, 0.f, 0.f, 1.f },
  });
}

Matrix4 Transform::perspective(float width, float height, float near, float far)
{
  float near2 = near * 2.f;
  float depth = far - near;

  return Matrix4({
    { near2 / width, 0, 0, 0 },
    { 0, near2 / height, 0, 0 },
    { 0, 0, -(far + near) / depth, -1 },
    { 0, 0, -near2 * far / depth, 0 },
  });
}

Matrix4 Transform::orthographic(float width, float height, float near, float far)
{
  float depth = far - near;

  return Matrix4({
    { 2 / width, 0, 0, 0 },
    { 0, 2 / height, 0, 0 },
    { 0, 0, -2 / depth, 0 },
    { 0, 0, (far + near) / -depth, 1 },
  });
}

Transform::Transform()
: orientation(Vector4::identity()), handleOwner(this)
{
  // initializers only
}

Transform::Transform(const Vector3& pos, const Vector4& orientation)
: position(pos), orientation(orientation), handleOwner(this)
{
  // initializers only
}

Handle<Transform> Transform::handle() const
{
  return handleOwner.get();
}

Vector3 Transform::globalPosition() const
{
  if (!parent)
    return position;
  return (parent->matrix() * Vector4(position, 1.f)).xyz();
}

Vector4 Transform::globalOrientation() const
{
  if (!parent)
    return orientation;
  return parent->globalOrientation() * orientation;
}

Vector3 Transform::forward() const
{
  return Pip::vForward.rotated(orientation);
}

Vector3 Transform::right() const
{
  return Pip::vRight.rotated(orientation);
}

Vector3 Transform::up() const
{
  return Pip::vUp.rotated(orientation);
}

float Transform::pitch() const
{
  auto [x, y, z, w] = orientation;

  float s = 2.0f * (w * x - y * z);
  if (s >= 1.f)
    return M_PI * .5f;
  else if (s <= -1.f)
    return M_PI * -.5f;
  else
    return std::asin(s);
}

float Transform::yaw() const
{
  auto [x, y, z, w] = orientation;

  return std::atan2(
    2.0f * (w * y + x * z),
    1.0f - 2.0f * (x * x + y * y)
  );
}

float Transform::roll() const
{
  auto [x, y, z, w] = orientation;

  return std::atan2(
    2.0f * (w * z + x * y),
    1.0f - 2.0f * (x * x + z * z)
  );
}

void Transform::setEulerAngles(float pitch, float yaw, float roll)
{
  orientation = fromEulerAngles(pitch, yaw, roll);
}

Matrix4 Transform::matrix(const Vector3& meshOrigin) const
{
  auto [x, y, z, w] = orientation;
  float xx2 = x * x * 2, yy2 = y * y * 2, zz2 = z * z * 2;
  float xy2 = x * y * 2, xz2 = x * z * 2, yz2 = y * z * 2;
  float wx2 = w * x * 2, wy2 = w * y * 2, wz2 = w * z * 2;

  auto [sx, sy, sz] = scale;
  auto [px, py, pz] = position;
  auto [ox, oy, oz] = meshOrigin;

  float m00 = (1 - (yy2 + zz2)) * sx;
  float m01 = (xy2 + wz2) * sx;
  float m02 = (xz2 - wy2) * sx;

  float m10 = (xy2 - wz2) * sy;
  float m11 = (1 - (xx2 + zz2)) * sy;
  float m12 = (yz2 + wx2) * sy;

  float m20 = (xz2 + wy2) * sz;
  float m21 = (yz2 - wx2) * sz;
  float m22 = (1 - (xx2 + yy2)) * sz;

  float tx = px - (ox * m00 + oy * m10 + oz * m20);
  float ty = py - (ox * m01 + oy * m11 + oz * m21);
  float tz = pz - (ox * m02 + oy * m12 + oz * m22);

  Matrix4 result({
    { m00, m01, m02, 0 },
    { m10, m11, m12, 0 },
    { m20, m21, m22, 0 },
    { tx,  ty,  tz,  1 },
  });
  if (parent) {
    return parent->matrix() * result;
  }
  return result;
}

Matrix3 Transform::normalMatrix() const
{
  Matrix4 mat = matrix();
  mat.invert();
  return Matrix3({
    { mat[0][0], mat[1][0], mat[2][0] },
    { mat[0][1], mat[1][1], mat[2][1] },
    { mat[0][2], mat[1][2], mat[2][2] },
  });
}

void Transform::lookAt(const Vector3& globalTarget, const Vector3& globalUp)
{
  Vector3 target = globalTarget;
  Vector3 _up = globalUp;

  if (parent) {
    target = (parent->matrix().inverted() * Vector4(target, 1.f)).xyz();
    _up.rotate(parent->globalOrientation().inverted());
  }

  Vector3 forward = target - position;
  if (forward.lengthSquared() < 1e-8f)
    return; // degenerate case: can't look at self
  forward.normalize();

  Vector3 right = forward.cross(_up);
  if (right.lengthSquared() < 1e-8f) {
    // Reference vector is parallel to forward vector
    // Override the reference vector to avoid gimbal lock
    Vector3 fix = Pip::vUp;
    if (std::abs(forward.dot(Pip::vUp)) > .9f)
      fix = Pip::vRight;
    right = forward.cross(fix);
  }
  right.normalize();
  Vector3 up = right.cross(forward);

  Vector4 rot = fromToRotation(Pip::vForward, forward, _up);
  orientation = fromToRotation(Pip::vUp.rotated(rot), up, forward) * rot;
  orientation.normalize();
}
