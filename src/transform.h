#ifndef PIP_TRANSFORM_H
#define PIP_TRANSFORM_H

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <span>
#include <sstream>
#include <stdexcept>
#include "stridespan.h"

class SingularMatrixException : public std::domain_error
{
public:
  SingularMatrixException();
};

// OpenGL matrices are column-major
template <int W, int H>
class Matrix
{
public:
  Matrix() = default;
  Matrix(std::initializer_list<std::span<float, H>> source)
  {
    for (int c = 0; c < W; c++) {
      column(c) = source.begin()[c];
    }
  }
  Matrix(std::initializer_list<float[H]> source)
  {
    for (int c = 0; c < W; c++) {
      for (int r = 0; r < H; r++) {
        data[c][r] = source.begin()[c][r];
      }
    }
  }
  Matrix(const Matrix<W, H>&) = default;
  Matrix(Matrix<W, H>&&) = default;

  Matrix<W, H>& operator=(const Matrix<W, H>&) = default;
  Matrix<W, H>& operator=(Matrix<W, H>&&) = default;

  bool operator==(const Matrix<W, H>& rhs) const
  {
    for (int i = 0; i < W; i++) {
      for (int j = 0; j < H; j++) {
        if (data[i][j] != rhs.data[i][j])
          return false;
      }
    }
    return true;
  }

  Matrix<W, H>& operator+=(const Matrix<W, H>& rhs)
  {
    for (int i = 0; i < W; i++) {
      for (int j = 0; j < H; j++) {
        data[i][j] += rhs.data[i][j];
      }
    }
    return *this;
  }

  Matrix<W, H> operator+(const Matrix<W, H>& rhs) const
  {
    return Matrix<W, H>(*this) += rhs;
  }

  Matrix<W, H>& operator-=(const Matrix<W, H>& rhs)
  {
    for (int i = 0; i < W; i++) {
      for (int j = 0; j < H; j++) {
        data[i][j] -= rhs.data[i][j];
      }
    }
    return *this;
  }

  Matrix<W, H> operator-(const Matrix<W, H>& rhs) const
  {
    return Matrix<W, H>(*this) -= rhs;
  }

  Matrix<W, H>& operator*=(float scalar)
  {
    for (int i = 0; i < W; i++) {
      for (int j = 0; j < H; j++) {
        data[i][j] *= scalar;
      }
    }
    return *this;
  }

  Matrix<W, H> operator*(float scalar) const
  {
    return Matrix<W, H>(*this) *= scalar;
  }

  template <int K>
  Matrix<K, H> operator*(const Matrix<K, W>& rhs) const
  {
    Matrix<K, H> result;
    for (int i = 0; i < K; i++) {
      for (int j = 0; j < H; j++) {
        for (int k = 0; k < W; k++) {
          result.data[i][j] += data[k][j] * rhs.data[i][k];
        }
      }
    }
    return result;
  }

  Matrix<W, H> operator*=(const Matrix<W, H>& rhs) requires (H == W)
  {
    return *this = *this * rhs;
  }

  std::span<float, H> column(int c)
  {
    return std::span<float, H>(data[c], H);
  }

  std::span<const float, H> column(int c) const
  {
    return std::span<const float, H>(data[c], H);
  }

  StrideSpan<float, H> row(int r)
  {
    auto span = std::span<float>(&data[0][r], W * H - r);
    return StrideSpan<float, H>(span);
  }

  StrideSpan<const float, H> row(int r) const
  {
    auto span = std::span<const float>(&data[0][r], W * H - r);
    return StrideSpan<const float, H>(span);
  }

  Matrix<H, W> transposed() const
  {
    Matrix<H, W> result;
    for (int i = 0; i < H; i++) {
      for (int j = 0; j < W; j++) {
        result.data[i][j] = data[j][i];
      }
    }
    return result;
  }

  Matrix<W, H>& invert() requires (H == W);

  Matrix<W, H> inverted() const requires (H == W)
  {
    Matrix<W, H> result(*this);
    return result.invert();
  }

  std::span<float, H> operator[](int c) { return column(c); }
  std::span<const float, H> operator[](int c) const { return column(c); }

  operator float() const requires (W == 1 && H == 1) { return data[0][0]; }
  operator const float*() const { return &data[0][0]; }

  float data[W][H] = { { 0 } };

  inline float& x() requires (W == 1)          { return data[0][0]; }
  inline float& y() requires (W == 1 && H > 1) { return data[0][1]; }
  inline float& z() requires (W == 1 && H > 2) { return data[0][2]; }
  inline float& w() requires (W == 1 && H > 3) { return data[0][3]; }

  inline float x() const requires (W == 1)          { return data[0][0]; }
  inline float y() const requires (W == 1 && H > 1) { return data[0][1]; }
  inline float z() const requires (W == 1 && H > 2) { return data[0][2]; }
  inline float w() const requires (W == 1 && H > 3) { return data[0][3]; }

  std::string toString() const
  {
    std::ostringstream ss;
    for (int i = 0; i < H; i++) {
      auto r = row(i);
      if (i == 0)
        ss << "[[";
      else
        ss << "\n [";
      for (float v : r) {
        ss << std::setw(7) << std::setprecision(3) << std::fixed << v << " ";
      }
      ss << "]";
    }
    ss << "]";
    return ss.str();
  }
};

template <int W, int H>
inline Matrix<W, H> operator*(float scalar, const Matrix<W, H>& mat)
{
  return mat * scalar;
}

template <int W, int H>
std::ostream& operator<<(std::ostream& os, const Matrix<W, H>& mat)
{
  return os << mat.toString();
}

extern template class Matrix<1, 1>;
extern template class Matrix<1, 2>;
extern template class Matrix<1, 3>;
extern template class Matrix<1, 4>;
extern template class Matrix<2, 2>;
extern template class Matrix<3, 3>;
extern template class Matrix<4, 4>;

using Vector2 = Matrix<1, 2>;
using Vector3 = Matrix<1, 3>;
using Vector4 = Matrix<1, 4>;
using Matrix2 = Matrix<2, 2>;
using Matrix3 = Matrix<3, 3>;
using Matrix4 = Matrix<4, 4>;

class Transform
{
public:
  static Matrix4 xRotation(float theta);
  static Matrix4 yRotation(float theta);
  static Matrix4 zRotation(float theta);
  static Matrix4 translation(float x, float y, float z);
  static Matrix4 scaling(float x, float y, float z);
  inline static Matrix4 scaling(float f) { return scaling(f, f, f); }
  static Matrix4 perspective(float width, float height, float near, float far);

  template <int W>
  static Matrix<W, W> identity()
  {
    Matrix<W, W> result;
    for (int i = 0; i < W; i++)
      result[i][i] = 1.f;
    return result;
  }
  inline static Matrix4 identity() { return identity<4>(); }

  Transform() = default;
  Transform(const Vector3& pos, const Vector3& rot = Vector3());

  Vector3 position;
  Vector3 eulerAngles;
  Vector3 scale = Vector3({{1, 1, 1}});

  Matrix4 matrix() const;
  Matrix3 normalMatrix() const;
};

// Invert using Gauss-Jordan elimination with partial pivoting
template <int W, int H>
Matrix<W, H>& Matrix<W, H>::invert() requires (H == W)
{
  Matrix<W, H> result(*this);
  *this = Transform::identity<W>();

  for (int i = 0; i != W; i++) {
    int pivot = i;
    float max = std::abs(result.data[i][i]);

    for (int r = i + 1; r != W; r++) {
      float val = std::abs(result.data[i][r]);
      if (val > max) {
        max = val;
        pivot = r;
      }
    }

    if (!max) {
      throw SingularMatrixException();
    }

    if (pivot != i) {
      std::ranges::swap_ranges(result.row(i), result.row(pivot));
      std::ranges::swap_ranges(row(i), row(pivot));
    }

    float inv = 1.f / result.data[i][i];
    for (int c = 0; c != W; c++) {
      data[c][i] *= inv;
      result.data[c][i] *= inv;
    }

    for (int r = 0; r != W; r++) {
      if (r == i) {
        continue;
      }
      float factor = result.data[i][r];
      if (factor != 0.f) {
        for (int c = 0; c != W; c++) {
          data[c][r] -= factor * data[c][i];
          result.data[c][r] -= factor * result.data[c][i];
        }
      }
    }
  }

  return *this;
}

#endif
