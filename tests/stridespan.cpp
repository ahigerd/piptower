#include "test.h"
#include "stridespan.h"
#include <vector>

TEST(StrideSpanIterator)
{
  std::vector<int> v = { 1, 2, 3, 4, 5, 6 };
  std::span<int> span(v.begin(), v.end());
  StrideSpan<int, 2> stride(span);

  auto iter = stride.begin();
  expect(*iter == 1);
  expect(*++iter == 3);
  expect(*++iter == 5);
  expect(++iter == stride.end());
}

TEST(StrideSpanForEach)
{
  std::vector<int> v = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
  std::span<int> span(v.begin() + 1, v.end());
  StrideSpan<int, 3> stride(span);

  auto iter = stride.begin();
  int expected = 2;
  for (int i : stride) {
    expect(i == expected);
    expected += 3;
  }
}
