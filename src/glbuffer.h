#ifndef PIP_GLBUFFER_H
#define PIP_GLBUFFER_H

#include "geometry.h"
#include "nanovg/nanovg.h"
#include <vector>
#include <GLES3/gl3.h>

namespace GLBufferContainer {
  template <typename T> struct Element {};

#define MAP_TYPE(CppType, GlType) template <> struct Element<CppType> { enum { Type = GlType, Bytes = sizeof(CppType), Length = 1 }; }
#define MAP_TYPE_VEC(CppType, GlType, ElementType, Count) template <> struct Element<CppType> { enum { Type = GlType, Bytes = sizeof(ElementType) * Count, Length = Count }; }
  MAP_TYPE(GLbyte, GL_BYTE);
  MAP_TYPE(GLubyte, GL_UNSIGNED_BYTE);
  MAP_TYPE(GLshort, GL_SHORT);
  MAP_TYPE(GLushort, GL_UNSIGNED_SHORT);
  MAP_TYPE(GLint, GL_INT);
  MAP_TYPE(GLuint, GL_UNSIGNED_INT);
  MAP_TYPE(GLfloat, GL_FLOAT);
  MAP_TYPE_VEC(Pip::PointF, GL_FLOAT, GLfloat, 2);
  MAP_TYPE_VEC(NVGcolor, GL_FLOAT, GLfloat, 4);
  //MAP_TYPE_VEC(std::vector2D, GL_FLOAT, GLfloat, 2);
  //MAP_TYPE_VEC(std::vector3D, GL_FLOAT, GLfloat, 3);
  //MAP_TYPE_VEC(std::vector4D, GL_FLOAT, GLfloat, 4);
#undef MAP_TYPE
#undef MAP_TYPE_VEC

  template <typename T>
  struct Container : public std::vector<T> {
    using Type = std::vector<T>;

    static void allocate(GLuint bufferType, const Type& data, int size)
    {
      glBufferData(bufferType, size, data.data(), GL_STATIC_DRAW);
    }
  };

  template <>
  struct Container<Pip::PointF> : public std::vector<Pip::PointF> {
    using Type = std::vector<Pip::PointF>;

    static void allocate(GLuint bufferType, const Type& data, int size)
    {
      int numCoords = data.size();
      std::vector<GLfloat> coords(2 * numCoords);
      for (int i = 0, j = 0; i < numCoords; i++) {
        const Pip::PointF& c = data[i];
        coords[j++] = c.x;
        coords[j++] = c.y;
      }
      glBufferData(bufferType, size, coords.data(), GL_STATIC_DRAW);
    }
  };

  template <>
  struct Container<NVGcolor> : public std::vector<NVGcolor> {
    using Type = std::vector<NVGcolor>;

    static void allocate(GLuint bufferType, const Type& data, int size)
    {
      int numColors = data.size();
      std::vector<GLfloat> colors(4 * numColors);
      for (int i = 0, j = 0; i < numColors; i++) {
        const NVGcolor& c = data[i];
        colors[j++] = c.r;
        colors[j++] = c.g;
        colors[j++] = c.b;
        colors[j++] = c.a;
      }
      glBufferData(bufferType, size, colors.data(), GL_STATIC_DRAW);
    }
  };
}

class GLBufferBase
{
public:
  enum BufferType {
    Vertex = GL_ARRAY_BUFFER,
    Element = GL_ELEMENT_ARRAY_BUFFER,
    Uniform = GL_UNIFORM_BUFFER,
  };

  GLBufferBase(BufferType bufferType, GLuint dataType);
  ~GLBufferBase();

  virtual int count() const = 0;
  virtual int elementSize() const = 0;
  virtual int elementLength() const = 0;
  int elementType() const;
  int bufferSize() const;

  bool bind();
  bool update();
  void release();

  operator GLuint() const { return m_buffer; }

protected:
  virtual void build() = 0;

  bool m_created;
  bool m_bound;
  bool m_dirty;
  BufferType m_bufferType;
  GLuint m_dataType;
  GLuint m_buffer;
};

template <typename T, int dataType = GLBufferContainer::Element<T>::Type>
class GLBuffer : public GLBufferBase
{
public:
  using VectorType = typename GLBufferContainer::Container<T>::Type;
  using iterator = typename VectorType::iterator;
  using const_iterator = typename VectorType::const_iterator;

  GLBuffer(const std::vector<T>& data = std::vector<T>(), BufferType type = Vertex)
  : GLBufferBase(type, dataType), m_data(data)
  {
    // initializers only
  }

  explicit GLBuffer(BufferType type)
  : GLBufferBase(type, dataType)
  {
    // initializers only
  }

  iterator begin() { return m_data.begin(); }
  iterator end() { return m_data.end(); }
  const_iterator begin() const { return m_data.begin(); }
  const_iterator end() const { return m_data.end(); }

  int count() const override { return m_data.size(); }
  int elementSize() const override { return GLBufferContainer::Element<T>::Bytes; }
  int elementLength() const override { return GLBufferContainer::Element<T>::Length; }

  const VectorType& vector() const { return m_data; };

  template <typename... ARGS>
  void emplace_back(ARGS... args)
  {
    m_dirty = true;
    m_data.emplace_back(std::forward<ARGS>(args)...);
  }

  void resize(int count)
  {
    m_dirty = true;
    m_data.resize(count);
  }

  T& operator[](int pos)
  {
    m_dirty = true;
    return m_data[pos];
  }

  const T& operator[](int pos) const
  {
    return m_data[pos];
  }

  GLBuffer<T>& operator=(const std::vector<T>& other)
  {
    m_dirty = true;
    m_data = other;
    return *this;
  }

  GLBuffer<T>& operator=(std::initializer_list<T> args)
  {
    m_dirty = true;
    m_data = args;
    return *this;
  }

protected:
  void build() override
  {
    GLBufferContainer::Container<T>::allocate(m_bufferType, m_data, bufferSize());
  }

private:
  VectorType m_data;
};

#endif
