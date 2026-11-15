#include "test.h"
#include "transform.h"
#define _USE_MATH_DEFINES
#include <cmath>

template <int H, int W>
bool approxEqual(const Matrix<H, W>& lhs, const Matrix<H, W>& rhs, float epsilon = 1e-6f)
{
  float error = -epsilon;
  for (int i = 0; i < W; i++) {
    for (int j = 0; j < H; j++) {
      error += std::abs(lhs[i][j] - rhs[i][j]);
    }
  }
  return error < 0;
}

TEST(IdentityInvertIdentity)
{
  Matrix4 i = Transform::identity();
  i.invert();
  expect(i == Transform::identity());
}

TEST(ComposeTranslate)
{
  Matrix4 tx = Transform::translation(10, 0, 0);
  Matrix4 ty = Transform::translation(0, 10, 0);
  Matrix4 tz = Transform::translation(0, 0, 10);
  Matrix4 expected = Transform::translation(10, 10, 10);
  expect(tx * ty * tz == expected);
  expect(tx * ty * tz == tz * ty * tx);
}

TEST(ComposeRotate)
{
  Matrix4 tx = Transform::translation(10, 0, 0);
  Matrix4 rot = Transform::yRotation(M_PI * 0.5f);
  Matrix4 txRot({
      { 0.f, 0.f, -1.f, 0.f },
      { 0.f, 1.f, 0.f, 0.f },
      { 1.f, 0.f, 0.f, 0.f },
      { 10.f, 0.f, 0.f, 1.f },
  });
  Matrix4 rotTx({
      { 0.f, 0.f, -1.f, 0.f },
      { 0.f, 1.f, 0.f, 0.f },
      { 1.f, 0.f, 0.f, 0.f },
      { 0.f, 0.f, -10.f, 1.f },
  });
  expect(approxEqual(tx * rot, txRot));
  expect(approxEqual(rot * tx, rotTx));
  expect(approxEqual(rot * rot * rot * rot, Transform::identity()));
}

TEST(RotateInvertRotate)
{
  Matrix4 rot = Transform::yRotation(M_PI * 0.1f);
  Matrix4 irot = rot.inverted();
  expect(approxEqual(rot * irot, Transform::identity()));
  expect(approxEqual(irot * rot, Transform::identity()));
}

TEST(Scaling)
{
  Matrix4 m = Transform::identity() * 2;
  Matrix4 scale = Transform::scaling(1, 2, 3);

  Matrix4 expected = Matrix4({
    { 2, 0, 0, 0 },
    { 0, 4, 0, 0 },
    { 0, 0, 6, 0 },
    { 0, 0, 0, 2 },
  });
  expect(approxEqual(m * scale, expected));

  Matrix4 inv = Matrix4({
    { 1, 0, 0, 0 },
    { 0, 1.f/2.f, 0, 0 },
    { 0, 0, 1.f/3.f, 0 },
    { 0, 0, 0, 1 },
  });
  expect(approxEqual(scale.inverted(), inv));
  expect(approxEqual(m * scale * inv, m));
}

TEST(MatrixRow)
{
  Matrix3 m({
    { 1, 2, 3 },
    { 4, 5, 6 },
    { 7, 8, 9 },
  });

  auto row = m.row(1);
  expect(row[0] == 2);
  expect(row[1] == 5);
  expect(row[2] == 8);
}
