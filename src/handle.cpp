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

HandleBase::HandleBase(HandleBase&& other)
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
  for (HandleSetBase* set : sets) {
    set->removeHandle(this);
  }
}

HandleBase& HandleBase::operator=(const HandleBase& other)
{
  if (this == &other)
    return *this;

  detachAll();

  owner = other.owner;
  sets = other.sets;
  if (owner)
    owner->addHandle(this);

  return *this;
}

HandleBase& HandleBase::operator=(HandleBase&& other)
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

  sets.clear();
  std::swap(sets, other.sets);
  for (HandleSetBase* set : sets) {
    set->removeHandle(&other);
    set->addHandle(this);
  }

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

HandleSetBase::HandleSetBase(HandleSetBase&& other)
{
  operator=(std::move(other));
}

HandleSetBase::~HandleSetBase()
{
  detachAll();
}

HandleSetBase& HandleSetBase::operator=(HandleSetBase&& other)
{
  if (&other == this)
    return *this;

  detachAll();

  handleSet.clear();
  std::swap(handleSet, other.handleSet);
  for (HandleBase* handle : handleSet) {
    handle->sets.erase(&other);
    handle->sets.insert(this);
  }

  return *this;
}

void HandleSetBase::detachAll()
{
  for (HandleBase* handle : handleSet) {
    handle->sets.erase(this);
  }
}

void HandleSetBase::addHandle(HandleBase* handle)
{
  if (handle) {
    handleSet.insert(handle);
  }
}

void HandleSetBase::removeHandle(HandleBase* handle)
{
  if (handle) {
    handleSet.erase(handle);
  }
}

}
