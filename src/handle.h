#ifndef PIP_HANDLE_H
#define PIP_HANDLE_H

// like weak_ptr but cooperates with an owner class
// to reduce overhead and simplify usage and cleanup.

#include <set>
#include <ranges>

namespace detail {

class HandleOwnerBase;
class HandleSetBase;

class HandleBase
{
  friend class HandleOwnerBase;
  friend class HandleSetBase;
private:
  void detachAll();

protected:
  HandleBase();
  HandleBase(HandleOwnerBase* owner);

  HandleOwnerBase* owner;
  std::set<HandleSetBase*> sets;

public:
  HandleBase(const HandleBase& other);
  HandleBase(HandleBase&& other);
  ~HandleBase();

  operator bool() const;

  HandleBase& operator=(const HandleBase& other);
  HandleBase& operator=(HandleBase&& other);

  void reset();
};

class HandleOwnerBase
{
  friend class HandleBase;
protected:
  HandleOwnerBase() = default;

  std::set<HandleBase*> handleSet;

  void addHandle(HandleBase* handle);
  void removeHandle(HandleBase* handle);

public:
  virtual ~HandleOwnerBase();
};

class HandleSetBase
{
  friend class HandleBase;
private:
  void detachAll();

protected:
  HandleSetBase() = default;

  void addHandle(HandleBase* handle);
  void removeHandle(HandleBase* handle);

  std::set<HandleBase*> handleSet;

public:
  HandleSetBase(const HandleSetBase&) = delete;
  HandleSetBase(HandleSetBase&&);
  virtual ~HandleSetBase();

  HandleSetBase& operator=(const HandleSetBase&) = delete;
  HandleSetBase& operator=(HandleSetBase&&);
};

}

template <typename T>
class Handle;

template <typename T>
class Handle;

template <typename T>
class HandleOwner : private detail::HandleOwnerBase
{
  friend class Handle<T>;
public:
  using Handle = ::Handle<T>;

  HandleOwner() = delete;
  explicit HandleOwner(T* data) : detail::HandleOwnerBase(), data(data) {}
  virtual ~HandleOwner() = default;

  Handle get() { return Handle(this); }

  auto handles() {
    return handleSet | std::views::transform([](detail::HandleBase* h) { return static_cast<Handle*>(h); });
  }

  auto handles() const {
    return handleSet | std::views::transform([](detail::HandleBase* h) { return static_cast<const Handle*>(h); });
  }

private:
  T* data;
};

template <typename T>
class Handle : public detail::HandleBase
{
  friend class HandleOwner<T>;
public:
  Handle() = default;
  Handle(const Handle<T>&) = default;
  Handle(Handle<T>&&) = default;

  Handle<T>& operator=(const Handle<T>&) = default;
  Handle<T>& operator=(Handle<T>&&) = default;

  T* get() {
    if (!owner)
      return nullptr;
    return ownerT()->data;
  }

  const T* get() const {
    if (!owner)
      return nullptr;
    return ownerT()->data;
  }

  T* operator*() { return get(); }
  const T* operator*() const { return get(); }
  T* operator->() { return get(); }
  const T* operator->() const { return get(); }

protected:
  Handle(detail::HandleOwnerBase* owner) : HandleBase(owner) {}

private:
  HandleOwner<T>* ownerT() { return static_cast<HandleOwner<T>*>(owner); }
  const HandleOwner<T>* ownerT() const { return static_cast<const HandleOwner<T>*>(owner); }
};

#endif
