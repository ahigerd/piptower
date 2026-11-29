#include "test.h"
#include "statemachine.h"

enum States
{
  Red,
  Yellow,
  Green
};

enum Actions
{
  Tick,
  Reset
};

void runCallback(const std::function<void()>& cb)
{
  if (cb)
    cb();
}

const StateMachine<States, Actions, std::function<void()>> smDef({
  {
    Red,
    {
      { Tick, Green, runCallback },
    }
  },
  {
    Yellow,
    {
      { Tick, Red },
      { Reset, Red },
    }
  },
  {
    Green,
    {
      { Tick, Yellow },
      { Reset, Red },
    }
  },
}, Red);

TEST(StateMachineAction)
{
  auto sm = smDef;
  expect(sm.state() == Red);
  expect(sm.action(Tick));
  expect(sm.state() == Green);
  expect(sm.action(Tick));
  expect(sm.state() == Yellow);
  expect(sm.action(Tick));
  expect(sm.state() == Red);
}

TEST(StateMachineReset)
{
  auto sm = smDef;
  // undefined action doesn't change state
  expect(!sm.action(Reset));
  expect(sm.state() == Red);
  sm.setState(Yellow);
  expect(sm.state() == Yellow);
  sm.action(Reset);
  expect(sm.state() == Red);
  sm.setState(Green);
  expect(sm.state() == Green);
  sm.action(Reset);
  expect(sm.state() == Red);
}

TEST(StateMachineCallback)
{
  bool called = false;
  std::function<void()> cb = [&called]() { called = true; };
  StateMachine<States, Actions, std::function<void()>> sm(smDef, cb);
  sm.setState(Yellow);
  sm.action(Tick);
  expect(!called);
  sm.action(Tick);
  expect(called);
}
