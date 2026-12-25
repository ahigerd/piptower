#include "test.h"
#include "delegate.h"

TEST(DelegatePrefix)
{
  bool good0 = false, good1 = false, good2 = false;
  Delegate<int, int> d([&]{ good0 = true; });
  d += [&](int a) { good1 = (a == 1); };
  d += [&](int a, int b) { good2 = (a == 1) && (b == 2); };

  d(1, 2);

  expect(good0);
  expect(good1);
  expect(good2);
}

TEST(DelegateMethods)
{
  struct Cls {
    void method() { ++calls; }
    int calls = 0;
  } obj;

  Delegate<> d(&obj, &Cls::method);
  d += { &obj, &Cls::method };
  d();

  expect(obj.calls == 2);
}
