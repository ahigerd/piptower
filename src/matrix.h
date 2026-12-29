#ifndef PIP_MATRIX_H
#define PIP_MATRIX_H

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
  static constexpr int width = W;
  static constexpr int height = H;

  static Matrix<W, H> identity() requires (W == H)
  {
    Matrix<W, W> result;
    for (int i = 0; i < W; i++)
      result[i][i] = 1.f;
    return result;
  }

  static Matrix<1, 4> identity() requires (W == 1 && H == 4)
  {
    return Matrix<1, 4>({{ 0, 0, 0, 1 }});
  }

  Matrix() = default;
  Matrix(std::initializer_list<std::span<float, H>> source)
  {
    for (int c = 0; c < W; c++) {
      for (int r = 0; r < H; r++) {
        data[c][r] = source.begin()[c][r];
      }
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

  Matrix(const Matrix<1, 3>& xyz, float w) requires (W == 1 && H == 4)
  {
    data[0][0] = xyz.x();
    data[0][1] = xyz.y();
    data[0][2] = xyz.z();
    data[0][3] = w;
  }

  Matrix<W, H>& operator=(const Matrix<W, H>&) = default;
  Matrix<W, H>& operator=(Matrix<W, H>&&) = default;

  [[nodiscard]]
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

  [[nodiscard]]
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

  [[nodiscard]]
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

  [[nodiscard]]
  Matrix<W, H> operator*(float scalar) const
  {
    return Matrix<W, H>(*this) *= scalar;
  }

  [[nodiscard]]
  Matrix<W, H> operator-() const requires (W > 1 || H > 1)
  {
    return *this * -1;
  }

  [[nodiscard]]
  float operator-() const requires (W == 1 && H == 1)
  {
    return -data[0][0];
  }

  template <int K>
  [[nodiscard]]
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

  Matrix<W, H> operator*=(const Matrix<W, H>& rhs) requires (W == H)
  {
    return *this = *this * rhs;
  }

  [[nodiscard]]
  std::span<float, H> column(int c)
  {
    return std::span<float, H>(data[c], H);
  }

  [[nodiscard]]
  std::span<const float, H> column(int c) const
  {
    return std::span<const float, H>(data[c], H);
  }

  [[nodiscard]]
  StrideSpan<float, H> row(int r)
  {
    auto span = std::span<float>(&data[0][r], W * H - r);
    return StrideSpan<float, H>(span);
  }

  [[nodiscard]]
  StrideSpan<const float, H> row(int r) const
  {
    auto span = std::span<const float>(&data[0][r], W * H - r);
    return StrideSpan<const float, H>(span);
  }

  [[nodiscard]]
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

  Matrix<1, 4>& invert() requires (W == 1 && H == 4);
  Matrix<W, H>& invert() requires (W == H);

  [[nodiscard]]
  Matrix<W, H> inverted() const requires (W == H || (W == 1 && H == 4))
  {
    Matrix<W, H> result(*this);
    return result.invert();
  }

  Matrix<W, H> abs() const
  {
    Matrix<W, H> result;
    for (int i = 0; i < W; i++) {
      for (int j = 0; j < H; j++) {
        result.data[i][j] = std::abs(data[i][j]);
      }
    }
    return result;
  }

  [[nodiscard]]
  std::span<float, H> operator[](int c) { return column(c); }
  [[nodiscard]]
  std::span<const float, H> operator[](int c) const { return column(c); }

  operator float() const requires (W == 1 && H == 1) { return data[0][0]; }
  operator const float*() const { return &data[0][0]; }

  float data[W][H] = { { 0 } };

  // structured bindings
  template <std::size_t I>
  float& get() requires (W == 1 && H > I) { return data[0][I]; }
  template <std::size_t I>
  float get() const requires (W == 1 && H > I) { return data[0][I]; }

  [[nodiscard]]
  inline float& x() requires (W == 1)          { return data[0][0]; }
  [[nodiscard]]
  inline float& y() requires (W == 1 && H > 1) { return data[0][1]; }
  [[nodiscard]]
  inline float& z() requires (W == 1 && H > 2) { return data[0][2]; }
  [[nodiscard]]
  inline float& w() requires (W == 1 && H > 3) { return data[0][3]; }

  [[nodiscard]]
  inline float x() const requires (W == 1)          { return data[0][0]; }
  [[nodiscard]]
  inline float y() const requires (W == 1 && H > 1) { return data[0][1]; }
  [[nodiscard]]
  inline float z() const requires (W == 1 && H > 2) { return data[0][2]; }
  [[nodiscard]]
  inline float w() const requires (W == 1 && H > 3) { return data[0][3]; }

  Matrix<1, 3> xyz() const requires (W == 1 && H >= 3) { return Matrix<1, 3>({{ x(), y(), z() }}); }

  [[nodiscard]]
  float dot(const Matrix<W, H>& other) const requires (W == 1)
  {
    float result = 0;
    for (int i = 0; i < H; i++)
      result += data[0][i] * other.data[0][i];
    return result;
  }

  [[nodiscard]]
  Matrix<1, 3> cross(const Matrix<1, 3>& other) const requires (W == 1 && H == 3);
  [[nodiscard]]
  float lengthSquared() const requires (W == 1) { return dot(*this); }
  [[nodiscard]]
  float length() const requires (W == 1) { return std::sqrt(lengthSquared()); }

  Matrix<1, 3>& rotate(const Matrix<1, 4>& quat) requires (W == 1 && H == 3);
  [[nodiscard]]
  Matrix<1, 3> rotated(const Matrix<1, 4>& quat) const requires (W == 1 && H == 3);

  Matrix<1, H>& normalize() requires (W == 1)
  {
    float scale = 1.f / length();
    for (int i = 0; i < H; i++)
      data[0][i] *= scale;
    return *this;
  }

  [[nodiscard]]
  Matrix<1, H> normalized() const requires (W == 1)
  {
    Matrix<1, H> result(*this);
    return result.normalize();
  }

  [[nodiscard]]
  std::string toString() const
  {
    std::ostringstream ss;
    if constexpr (W == 1)
      ss << "[";
    for (int i = 0; i < H; i++) {
      auto r = row(i);
      if constexpr (W > 1) {
        if (i == 0)
          ss << "[[";
        else
          ss << "\n [";
      }
      for (float v : r) {
        ss << std::setw(7) << std::setprecision(3) << std::fixed << v << " ";
      }
      if constexpr (W > 1)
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

// Quaternion multiplication
Vector4 operator*(const Vector4& lhs, const Vector4& rhs);
inline Vector4& operator*=(Vector4& lhs, const Vector4& rhs) { return lhs = lhs * rhs; }

// Invert using Gauss-Jordan elimination with partial pivoting
template <int W, int H>
Matrix<W, H>& Matrix<W, H>::invert() requires (W == H)
{
  Matrix<W, H> result(*this);
  *this = Matrix<W, H>::identity();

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

// Structured binding helpers
namespace std {
template <int H>
struct tuple_size<Matrix<1, H>> : std::integral_constant<std::size_t, H> {};

template <std::size_t I, int H>
struct tuple_element<I, Matrix<1, H>> {
  using type = float;
};
}

namespace Pip {
extern Vector3 vUp;
extern Vector3 vDown;
extern Vector3 vForward;
extern Vector3 vBack;
extern Vector3 vRight;
extern Vector3 vLeft;
}

#endif
