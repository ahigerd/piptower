#include "glbuffer.h"
#include "pipsystem.h"

GLBufferBase::GLBufferBase(GLBufferBase::BufferType bufferType, GLuint dataType)
: m_created(false), m_bound(false), m_dirty(true), m_bufferType(bufferType), m_dataType(dataType), m_buffer(0)
{
  // initializers only
}

GLBufferBase::GLBufferBase(GLBufferBase&& other) noexcept
: m_created(other.m_created), m_bound(other.m_bound), m_dirty(other.m_dirty), m_bufferType(other.m_bufferType),
  m_dataType(other.m_dataType), m_buffer(other.m_buffer)
{
  other.m_created = false;
  other.m_bound = false;
  other.m_buffer = 0;
}

GLBufferBase::~GLBufferBase()
{
  if (m_created && !PipSystem::isShuttingDown()) {
    glDeleteBuffers(1, &m_buffer);
  }
}

GLBufferBase& GLBufferBase::operator=(GLBufferBase&& other) noexcept
{
  if (this == &other)
    return *this;

  if (m_created) {
    // destroy old buffer
    glDeleteBuffers(1, &m_buffer);
  }

  m_created = other.m_created;
  other.m_created = false;
  m_bound = other.m_bound;
  other.m_bound = false;
  m_dirty = other.m_dirty;
  m_bufferType = other.m_bufferType;
  m_dataType = other.m_dataType;
  m_buffer = other.m_buffer;
  other.m_buffer = 0;

  return *this;
}

bool GLBufferBase::bind()
{
  if (!m_created) {
    glGenBuffers(1, &m_buffer);
#ifndef NDEBUG
    if (PipSystem::glError()) {
      return false;
    }
#endif
    m_created = true;
  }
  glBindBuffer(m_bufferType, m_buffer);
#ifndef NDEBUG
  if (PipSystem::glError()) {
    return false;
  }
#endif
  m_bound = true;
  if (m_dirty) {
    build();
    m_dirty = false;
  }
  return true;
}

bool GLBufferBase::update()
{
  if (m_created && m_dirty) {
    glBindBuffer(m_bufferType, m_buffer);
    build();
    m_dirty = false;
    glBindBuffer(m_bufferType, 0);
#ifndef NDEBUG
    if (PipSystem::glError()) {
      return false;
    }
#endif
  }
  return true;
}

void GLBufferBase::release()
{
  if (m_bound) {
    glBindBuffer(m_bufferType, 0);
    m_bound = false;
  }
}

int GLBufferBase::bufferSize() const
{
  return count() * elementSize();
}

int GLBufferBase::elementType() const
{
  return m_dataType;
}
