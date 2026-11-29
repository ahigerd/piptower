#ifndef PIP_STATEMACHINE_H
#define PIP_STATEMACHINE_H

#include <functional>
#include <map>
#include <utility>

namespace StateMachine_detail {
  template <typename C> struct CB { using type = std::function<void(C)>; };
  template <> struct CB<void> { using type = std::function<void()>; };
}

template <typename State, typename Action, typename Context = void>
class StateMachine
{
public:
  using Callback = StateMachine_detail::CB<Context>::type;
  struct InitializerTransition {
    Action action;
    State state;
    Callback callback;
  };
  using InitializerRow = std::pair<State, std::initializer_list<InitializerTransition>>;

  StateMachine(std::initializer_list<InitializerRow> transitionTable, State initial)
  : m_state(initial)
  {
    for (auto [s, ts] : transitionTable) {
      for (auto [a, t, cb] : ts) {
        transitions[{ s, a }] = { t, cb };
      }
    }
  }

  template <typename C>
  StateMachine(std::initializer_list<InitializerRow> transitionTable, State initial, C context)
  requires (!std::is_void_v<C> && std::is_same_v<C, Context>)
  : StateMachine(transitionTable, initial)
  {
    m_context = context;
  }

  // copy transitions, replace context
  template <typename C>
  StateMachine(const StateMachine<State, Action, Context>& base, C context = C())
  requires (!std::is_void_v<C> && std::is_same_v<C, Context>)
  : transitions(base.transitions), m_state(base.m_state), m_context(context)
  {
    // initializers only
  }

  State state() const { return static_cast<State>(m_state); }
  void setState(State s) { m_state = s; }

  // returns true if state changed
  bool action(Action action)
  {
    auto iter = transitions.find({ m_state, action });
    if (iter != transitions.end()) {
      if (m_state == iter->second.first)
        return false;
      m_state = iter->second.first;
      if (iter->second.second)
        invoke(iter->second.second);
      return true;
    }
    return false;
  }

private:
  void invoke(const Callback& cb)
  requires (!std::is_void_v<Context>)
  {
    cb(m_context);
  }

  void invoke(const Callback& cb)
  requires (std::is_void_v<Context>)
  {
    cb();
  }

  std::map<std::pair<State, Action>, std::pair<State, Callback>> transitions;
  State m_state;
  std::conditional_t<std::is_void_v<Context>, void*, Context> m_context;
};

#endif
