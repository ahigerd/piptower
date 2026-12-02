#ifndef PIP_GLSHADER_H
#define PIP_GLSHADER_H

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "glbuffer.h"

class BoundShader;

class GLShader
{
public:
  static GLShader* loadCached(const std::string& name, int n = 0);

  GLShader();
  ~GLShader();

  enum Type {
    Fragment,
    Vertex,
  };
  bool addShader(Type type, const std::string& name, int n = 0);
  bool link();

  struct UseReleaser {
  public:
    UseReleaser(UseReleaser&& other);
    ~UseReleaser();

    GLShader* const shader;

  private:
    friend class GLShader;
    UseReleaser(GLShader* shader);
    bool doRelease;
  };
  UseReleaser use();

  std::unique_ptr<BoundShader> bind();

  inline std::uint32_t handle() const { return program; }

private:
  friend class BoundShader;
  std::uint32_t program;
  std::vector<std::uint32_t> shaders;
};

class BoundShader
{
private:
  friend class GLShader;
  BoundShader(GLShader* shader);

  std::map<std::string, std::int32_t> vertexVars;
  std::map<std::string, std::int32_t> uniformVars;
  std::map<int, GLBufferBase*> vbos;
  GLShader* shader;
  //std::uint32_t vao;

public:
  ~BoundShader();

  struct UseReleaser {
  public:
    UseReleaser(UseReleaser&& other);
    ~UseReleaser();

    BoundShader* const bound;
    BoundShader* operator->() { return bound; }

  private:
    friend class BoundShader;
    UseReleaser() = delete;
    UseReleaser(BoundShader* bound, GLShader::UseReleaser&& shader);
    bool doRelease;
    GLShader::UseReleaser shaderUse;
  };
  UseReleaser use();

  inline std::uint32_t handle() const { return shader->handle(); }
  //inline std::uint32_t vaoHandle() const { return vao; }

  bool bindVBO(const std::string& vertexVar, GLBufferBase* buffer, bool optional = false);

  std::int32_t uniform(const std::string& name) const;
};

#endif
