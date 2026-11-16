#include "matrix.h"

namespace Pip {
Vector3 vUp({{ 0, 1, 0 }});
Vector3 vDown = -vUp;
Vector3 vBack({{ 0, 0, 1 }});
Vector3 vForward = -vBack;
Vector3 vRight({{ 1, 0, 0 }});
Vector3 vLeft = -vRight;
}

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

template <int W, int H>
Matrix<1, 3> Matrix<W, H>::cross(const Matrix<1, 3>& other) const requires (W == 1 && H == 3)
{
  return Vector3({{
    y() * other.z() - z() * other.y(),
    z() * other.x() - x() * other.z(),
    x() * other.y() - y() * other.x(),
  }});
}

Vector4 operator*(const Vector4& lhs, const Vector4& rhs)
{
  auto [ax, ay, az, aw] = lhs;
  auto [bx, by, bz, bw] = rhs;
  return Vector4({{
    aw * bx + ax * bw + ay * bz - az * by,
    aw * by - ax * bz + ay * bw + az * bx,
    aw * bz + ax * by - ay * bx + az * bw,
    aw * bw - ax * bx - ay * by - az * bz
  }});
}

template <int W, int H>
Matrix<1, 3>& Matrix<W, H>::rotate(const Matrix<1, 4>& quat) requires (W == 1 && H == 3)
{
  auto [x, y, z, w] = quat;
  Vector3 u({{ x, y, z }});
  Vector3 uv = u.cross(*this);
  return *this += 2 * (uv * w + u.cross(uv));
}

template <int W, int H>
Matrix<1, 3> Matrix<W, H>::rotated(const Matrix<1, 4>& quat) const requires (W == 1 && H == 3)
{
  Matrix<1, 3> result(*this);
  return result.rotate(quat);
}

template <int W, int H>
Matrix<1, 4>& Matrix<W, H>::invert() requires (W == 1 && H == 4)
{
  float ll = lengthSquared();
  if (ll == 0.f) {
    throw SingularMatrixException();
  }
  float factor = 1.f / ll;
  x() *= -factor;
  y() *= -factor;
  z() *= -factor;
  w() *= factor;
  return *this;
}
