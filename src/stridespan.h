#ifndef PIP_STRIDESPAN_H
#define PIP_STRIDESPAN_H

#include <span>

// emscripten's compiler is missing some C++23 features
template <typename T, int STRIDE>
class StrideSpan
{
public:
  struct iterator : public std::span<T>::iterator
  {
    iterator() = default;
    iterator(const iterator&) = default;
    iterator(iterator&&) = default;
    iterator(StrideSpan* span, const std::span<T>::iterator& other) : std::span<T>::iterator(other), span(span) {}
    iterator(StrideSpan* span, std::span<T>::iterator&& other) : std::span<T>::iterator(std::move(other)), span(span) {}

    iterator& operator=(const iterator&) = default;
    iterator& operator=(iterator&&) = default;

    iterator& operator+=(int count) {
      std::span<T>::iterator::operator+=(STRIDE * count);
      if (*this >= span->end())
        *this = span->end();
      return *this;
    }
    iterator& operator++() { *this += 1; return *this; }
    iterator& operator++(int) { iterator r = *this; (*this)++; return r; }

    iterator& operator-=(int count) {
      std::span<T>::iterator::operator-=(STRIDE * count);
      if (*this <= span->begin())
        *this = span->begin();
      return *this;
    }
    iterator& operator--() { (*this) -= 1; return *this; }
    iterator& operator--(int) { iterator r = *this; (*this)--; return r; }

    StrideSpan* span;
  };

  struct const_iterator : public std::span<T>::const_iterator
  {
    const_iterator() = default;
    const_iterator(const const_iterator&) = default;
    const_iterator(const_iterator&&) = default;
    const_iterator(StrideSpan* span, const std::span<T>::const_iterator& other) : std::span<T>::const_iterator(other), span(span) {}
    const_iterator(StrideSpan* span, std::span<T>::const_iterator&& other) : std::span<T>::const_iterator(std::move(other)), span(span) {}

    const_iterator& operator=(const const_iterator&) = default;
    const_iterator& operator=(const_iterator&&) = default;

    const_iterator& operator+=(int count) {
      std::span<T>::const_iterator::operator+=(STRIDE * count);
      if (*this >= span->end())
        *this = span->end();
      return *this;
    }
    const_iterator& operator++() { *this += 1; return *this; }
    const_iterator& operator++(int) { const_iterator r = *this; (*this)++; return r; }

    const_iterator& operator-=(int count) {
      std::span<T>::const_iterator::operator-=(STRIDE * count);
      if (*this <= span->begin())
        *this = span->begin();
      return *this;
    }
    const_iterator& operator--() { (*this) -= 1; return *this; }
    const_iterator& operator--(int) { const_iterator r = *this; (*this)--; return r; }

    StrideSpan* span;
  };

  StrideSpan() = default;
  StrideSpan(const StrideSpan<T, STRIDE>&) = default;
  StrideSpan(StrideSpan<T, STRIDE>&&) = default;
  StrideSpan(const std::span<T>& span) : span(span) {}
  StrideSpan(std::span<T>&& span) : span(std::move(span)) {}

  StrideSpan& operator=(const StrideSpan<T, STRIDE>&) = default;
  StrideSpan& operator=(StrideSpan<T, STRIDE>&&) = default;
  StrideSpan& operator=(const std::span<T>& span) { this->span = span; return *this; }
  StrideSpan& operator=(std::span<T>&& span) { this->span = std::move(span); return *this; }

  iterator begin() { return iterator(this, span.begin()); }
  const_iterator begin() const { return const_iterator(this, span.cbegin()); }
  inline const_iterator cbegin() const { return begin(); }

  iterator end() { return iterator(this, span.end()); }
  const_iterator end() const { return const_iterator(this, span.cend()); }
  inline const_iterator cend() const { return end(); }

  T& operator[](int i) { return span[i * STRIDE]; }
  T operator[](int i) const { return span[i * STRIDE]; }

private:
  std::span<T> span;
};

#endif
