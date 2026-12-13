#ifndef PIP_GLSHADER_H
#define PIP_GLSHADER_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "pipsystem.h"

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

  inline std::uint32_t handle() const { return program; }

  std::string name;

  std::int32_t uniform(const std::string& name) const;
  std::int32_t attribute(const std::string& name) const;

  template <auto FN, typename... ARGS>
  bool setUniform(const std::string& name, ARGS... args)
  {
    std::int32_t index = uniform(name);
    if (index >= 0) {
      FN(index, std::forward<ARGS>(args)...);
      return PipSystem::glError(this->name + ":" + name + " " + std::to_string(index));
    }
    return true;
  }

private:
  void reflect();

  std::uint32_t program;
  std::vector<std::uint32_t> shaders;
  std::map<std::string, std::int32_t> vertexVars;
  std::map<std::string, std::int32_t> uniformVars;
};

#endif
