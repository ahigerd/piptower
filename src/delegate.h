#ifndef PIP_DELEGATE_H
#define PIP_DELEGATE_H

#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>
#include <deque>

template <typename... ARGS>
requires (std::is_convertible_v<ARGS&, ARGS> && ...)
class Delegate
{
  using Functor = std::function<void(ARGS...)>;
  std::deque<Functor> functors;

  template <typename FUNC, std::size_t... SEQ>
  static constexpr bool prefixMatch(std::index_sequence<SEQ...>)
  {
    return std::is_invocable_v<FUNC&, std::tuple_element_t<SEQ, std::tuple<ARGS...>>...>;
  }

  template <typename FUNC, int LEN = sizeof...(ARGS)>
  static constexpr int arity()
  {
    if constexpr (prefixMatch<FUNC>(std::make_index_sequence<LEN>{}))
      return LEN;
    else if constexpr (LEN > 0)
      return arity<FUNC, LEN - 1>();
    return -1;
  }

  template <typename FUNC, std::size_t... SEQ>
  static Functor wrap(FUNC&& func, std::index_sequence<SEQ...>)
  {
    return [fn = std::forward<FUNC>(func)](ARGS... args) mutable -> void {
      auto fwd = std::forward_as_tuple(std::forward<ARGS>(args)...);
      std::invoke(fn, std::get<SEQ>(std::move(fwd))...);
    };
  }

  template <typename T, typename METHOD>
  static auto thisBind(T* obj, METHOD method)
  {
    return [=]<typename... CALL_ARGS>(CALL_ARGS&&... args)
      requires std::is_invocable_v<METHOD&, T*&, CALL_ARGS...>
    {
      std::invoke(method, obj, std::forward<CALL_ARGS>(args)...);
    };
  }

  template <typename T, typename METHOD>
  using BoundMethod = decltype(thisBind(std::declval<T*>(), std::declval<METHOD>()));

  template <typename T, typename METHOD>
  static constexpr int boundArity()
  {
    return arity<BoundMethod<T, METHOD>>();
  }

  template <typename FUNC>
  static constexpr auto argSeq()
  {
    return std::make_index_sequence<arity<std::decay_t<FUNC>>()>{};
  }

  template <typename FUNC>
  static constexpr bool isCallable()
  {
    if constexpr (std::is_same_v<std::remove_cvref_t<FUNC>, Delegate>)
      return false;
    else if constexpr (!std::is_copy_constructible_v<std::decay_t<FUNC>>)
      return false;
    else
      return arity<std::decay_t<FUNC>>() >= 0;
  }

  template <typename T, typename METHOD>
  static constexpr bool isCallable()
  {
    if constexpr (!std::is_member_function_pointer_v<METHOD>)
      return false;
    else
      return boundArity<T, METHOD>() >= 0;
  }

public:
  Delegate() noexcept = default;
  Delegate(std::nullptr_t) noexcept {}
  Delegate(const Delegate&) = default;
  Delegate(Delegate&&) = default;

  template <typename FUNC>
  requires (isCallable<FUNC>())
  Delegate(FUNC&& func) { add(std::forward<FUNC>(func)); }

  template <typename T, typename METHOD>
  requires (isCallable<T, METHOD>())
  Delegate(T* obj, METHOD method) { add(obj, method); }

  Delegate& operator=(const Delegate&) = default;
  Delegate& operator=(Delegate&&) = default;

  void operator()(ARGS... args) const
  {
    for (int i = 0; i < functors.size(); i++) {
      functors[i](args...);
    }
  }

  explicit operator bool() const
  {
    return !functors.empty();
  }

  template <typename FUNC>
  requires (isCallable<FUNC>())
  void add(FUNC&& func)
  {
    if constexpr (requires { bool(func); }) {
      if (!func)
        return;
    }
    functors.emplace_back(wrap(std::forward<FUNC>(func), argSeq<std::decay_t<FUNC>>()));
  }

  template <typename T, typename METHOD>
  requires (isCallable<T, METHOD>())
  void add(T* obj, METHOD method)
  {
    if (!obj || !method)
      return;
    functors.emplace_back(wrap(thisBind(obj, method), argSeq<BoundMethod<T, METHOD>>()));
  }

  template <typename FUNC>
  requires (isCallable<FUNC>())
  Delegate& operator+=(FUNC&& func)
  {
    add(std::forward<FUNC>(func));
    return *this;
  }

  Delegate& operator+=(const Delegate& other)
  {
    for (auto& functor : other.functors) {
      add(functor);
    }
    return *this;
  }
};

#endif
