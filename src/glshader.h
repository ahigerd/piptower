#ifndef PIP_GLSHADER_H
#define PIP_GLSHADER_H

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "glbuffer.h"
#include "pipsystem.h"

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

  BoundShader* bind();

  inline std::uint32_t handle() const { return program; }

  std::string name;

private:
  friend class BoundShader;
  std::uint32_t program;
  std::vector<std::uint32_t> shaders;
  std::unique_ptr<BoundShader> bound;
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

  template <auto FN, typename... ARGS>
  bool setUniform(const std::string& name, ARGS... args)
  {
    GLint index = uniform(name);
    if (index >= 0) {
      FN(index, std::forward<ARGS>(args)...);
      return PipSystem::glError(shader->name + ":" + name + " " + std::to_string(index));
    }
    return true;
  }

};

#endif
