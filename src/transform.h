#ifndef PIP_TRANSFORM_H
#define PIP_TRANSFORM_H

#include "handle.h"
#include "matrix.h"

class Transform
{
public:
  // Quaternion constructors
  static Vector4 fromToRotation(const Vector3& from, const Vector3& to, const Vector3& lockAxis);
  static Vector4 fromAxisAngle(const Vector3& axis, float radians);
  static Vector4 fromEulerAngles(float pitch, float yaw, float roll);
  static Vector3 toEulerAngles(const Vector4& orientation);
  static Vector4 slerp(float t, const Vector4& from, const Vector4& to);
  static float lerp(float t, float from, float to);
  template <int W, int H>
  static Matrix<W, H> lerp(float t, const Matrix<W, H>& from, const Matrix<W, H>& to) {
    Matrix<W, H> result;
    for (int x = 0; x < W; x++) {
      for (int y = 0; y < H; y++) {
        result[x][y] = lerp(t, from[x][y], to[x][y]);
      }
    }
    return result;
  }

  // Matrix constructors
  inline static Matrix4 identity() { return Matrix4::identity(); }
  static Matrix4 xRotation(float theta);
  static Matrix4 yRotation(float theta);
  static Matrix4 zRotation(float theta);
  static Matrix4 translation(float x, float y, float z);
  static Matrix4 scaling(float x, float y, float z);
  inline static Matrix4 scaling(float f) { return scaling(f, f, f); }
  static Matrix4 perspective(float width, float height, float near, float far);
  static Matrix4 orthographic(float width, float height, float near, float far);

  Transform();
  Transform(const Transform&) = delete;
  Transform(Transform&&) = delete;
  Transform(const Vector3& pos, const Vector4& orientation = Vector4::identity());

  Transform& operator=(const Transform&) = delete;
  Transform& operator=(Transform&&) = delete;

  Handle<Transform> handle() const;

  Handle<Transform> parent;
  Vector3 position;
  Vector4 orientation;
  Vector3 scale = Vector3({{1, 1, 1}});

  Vector3 globalPosition() const;
  Vector4 globalOrientation() const;

  Vector3 forward() const;
  Vector3 right() const;
  Vector3 up() const;

  float yaw() const;
  float pitch() const;
  float roll() const;
  void setEulerAngles(float pitch, float yaw, float roll);

  Matrix4 matrix(const Vector3& meshOrigin = Vector3({{ 0, 0, 0 }})) const;
  Matrix3 normalMatrix() const;

  void lookAt(const Vector3& target, const Vector3& up = Pip::vUp);
  inline void lookAt(const Transform& target, const Vector3& up = Pip::vUp) { lookAt(target.globalPosition(), up); }

private:
  mutable HandleOwner<Transform> handleOwner;
};
#endif
