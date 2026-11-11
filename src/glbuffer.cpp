#include "glbuffer.h"
#include "pipsystem.h"

GLBufferBase::GLBufferBase(GLBufferBase::BufferType glType, GLuint dataType)
: m_created(false), m_bound(false), m_dirty(true), m_glType(glType), m_dataType(dataType)
{
  // initializers only
}

GLBufferBase::~GLBufferBase()
{
  if (m_created) {
    glBindBuffer(m_glType, 0);
    glDeleteBuffers(1, &m_buffer);
  }
}

bool GLBufferBase::bind()
{
  if (!m_created) {
    if (m_glType == Vertex) {
      glGenBuffers(1, &m_buffer);
      if (PipSystem::glError()) {
        return false;
      }
    }
    m_created = true;
  }
  glBindBuffer(m_glType, m_buffer);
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

void GLBufferBase::release()
{
  if (m_bound) {
    glBindBuffer(m_glType, 0);
    m_bound = false;
    m_dirty = true;
  }
}

int GLBufferBase::bufferSize() const
{
  return count() * elementSize();
}
