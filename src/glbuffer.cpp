#include "glbuffer.h"
#include "pipsystem.h"

GLBufferBase::GLBufferBase(GLBufferBase::BufferType bufferType, GLuint dataType)
: m_created(false), m_bound(false), m_dirty(true), m_bufferType(bufferType), m_dataType(dataType)
{
  // initializers only
}

GLBufferBase::~GLBufferBase()
{
  if (m_created) {
    glBindBuffer(m_bufferType, 0);
    glDeleteBuffers(1, &m_buffer);
  }
}

bool GLBufferBase::bind()
{
  if (!m_created) {
    glGenBuffers(1, &m_buffer);
    if (PipSystem::glError()) {
      return false;
    }
    m_created = true;
  }
  glBindBuffer(m_bufferType, m_buffer);
  if (PipSystem::glError()) {
    return false;
  }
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
    if (PipSystem::glError()) {
      return false;
    }
  }
  return true;
}

void GLBufferBase::release()
{
  if (m_bound) {
    glBindBuffer(m_bufferType, 0);
    m_bound = false;
    m_dirty = true;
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
