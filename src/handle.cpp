#include "handle.h"

namespace detail {

HandleBase::HandleBase()
: owner(nullptr)
{
  // initializers only
}

HandleBase::HandleBase(HandleOwnerBase* owner)
: owner(owner)
{
  owner->addHandle(this);
}

HandleBase::HandleBase(const HandleBase& other)
: owner(nullptr)
{
  operator=(other);
}

HandleBase::HandleBase(HandleBase&& other) noexcept
: owner(nullptr)
{
  operator=(std::move(other));
}

HandleBase::~HandleBase()
{
  detachAll();
}

void HandleBase::detachAll()
{
  if (owner) {
    owner->removeHandle(this);
  }
}

HandleBase& HandleBase::operator=(const HandleBase& other)
{
  if (this == &other)
    return *this;

  detachAll();

  owner = other.owner;
  if (owner)
    owner->addHandle(this);

  return *this;
}

HandleBase& HandleBase::operator=(HandleBase&& other) noexcept
{
  if (this == &other)
    return *this;

  detachAll();

  owner = other.owner;
  if (owner) {
    owner->addHandle(this);
    owner->removeHandle(&other);
  }
  other.owner = nullptr;

  return *this;
}

HandleBase::operator bool() const
{
  return owner;
}

void HandleBase::reset()
{
  detachAll();
  owner = nullptr;
}

HandleOwnerBase::~HandleOwnerBase()
{
  for (HandleBase* handle : handleSet) {
    handle->owner = nullptr;
  }
}

void HandleOwnerBase::addHandle(HandleBase* handle)
{
  if (handle) {
    handleSet.insert(handle);
  }
}

void HandleOwnerBase::removeHandle(HandleBase* handle)
{
  if (handle) {
    handleSet.erase(handle);
  }
}

}
