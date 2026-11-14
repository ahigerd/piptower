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

Transform::Transform()
{
}
