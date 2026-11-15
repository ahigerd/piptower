#include "transform.h"
#include <cmath>

template class Matrix<1, 1>;
template class Matrix<1, 2>;
template class Matrix<1, 3>;
template class Matrix<1, 4>;
template class Matrix<2, 2>;
template class Matrix<3, 3>;
template class Matrix<4, 4>;

SingularMatrixException::SingularMatrixException()
: std::domain_error("non-invertible matrix")
{
  // initializers only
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
    { c,   -s,  0.f, 0.f },
    { s,   c,   0.f, 0.f },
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

Transform::Transform(const Vector3& pos, const Vector3& rot)
: position(pos), eulerAngles(rot)
{
  // initializers only
}

Matrix4 Transform::matrix() const
{
  Matrix4 result = translation(position.x(), position.y(), position.z());
  if (eulerAngles.x())
    result *= xRotation(eulerAngles.x());
  if (eulerAngles.y())
    result *= yRotation(eulerAngles.y());
  if (eulerAngles.z())
    result *= zRotation(eulerAngles.z());
  return result * scaling(scale.x(), scale.y(), scale.z());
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
