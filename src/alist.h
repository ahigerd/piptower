#ifndef PIP_ALIST_H
#define PIP_ALIST_H

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename K, typename V>
class AList : public std::vector<std::pair<K, V>>
{
  using VEC = std::vector<std::pair<K, V>>;
public:
  using value_type = VEC::value_type;
  using key_type = K;
  using mapped_type = V;

  AList() = default;
  AList(const AList&) = default;
  AList(AList&&) = default;

  AList& operator=(const AList&) = default;
  AList& operator=(AList&&) = default;

  const value_type& atIndex(std::size_t index) const {
    return VEC::operator[](index);
  }

  V& at(const K& key) {
    auto iter = find(key);
    if (iter == VEC::end())
      throw std::out_of_range("AList::at");
    return iter->second;
  }

  const V& at(const K& key) const {
    auto iter = find(key);
    if (iter == VEC::cend())
      throw std::out_of_range("AList::at");
    return iter->second;
  }

  V& operator[](const K& key) {
    auto iter = find(key);
    if (iter == VEC::end()) {
      VEC::emplace_back(value_type(key, V()));
      return VEC::back().second;
    }
    return iter->second;
  }

  V& operator[](K&& key) {
    auto iter = find(key);
    if (iter == VEC::end()) {
      VEC::emplace_back(value_type(std::move(key), V()));
      return VEC::back().second;
    }
    return iter->second;
  }

  template <typename T>
  VEC::iterator find(const T& key) {
    for (auto iter = VEC::begin(); iter != VEC::end(); ++iter) {
      if (iter->first == key)
        return iter;
    }
    return VEC::end();
  }

  template <typename T>
  VEC::const_iterator find(const T& key) const {
    for (auto iter = VEC::cbegin(); iter != VEC::cend(); ++iter) {
      if (iter->first == key)
        return iter;
    }
    return VEC::cend();
  }

  template <typename T>
  bool contains(const T& key) const {
    auto iter = find(key);
    return iter != VEC::cend();
  }

  template <typename T, typename... ARGS>
  void emplace(const T& key, ARGS&&... args) {
    auto iter = find(key);
    if (iter != VEC::end()) {
      iter->second = V(std::forward<ARGS>(args)...);
    } else {
      VEC::emplace_back(key, std::forward<ARGS>(args)...);
    }
  }
};

#endif
