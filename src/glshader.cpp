#include "glshader.h"
#include "pipsystem.h"
#include <format>
#include <iostream>
#include <fstream>
#include <utility>
#include <GLES3/gl3.h>

static std::map<std::string, std::unique_ptr<GLShader>> shaderCache;

GLShader* GLShader::loadCached(const std::string& name, int n)
{
  std::string key = name;
  if (n)
    key += "_" + std::to_string(n);
  auto iter = shaderCache.find(key);
  if (iter != shaderCache.end())
    return iter->second.get();

  std::unique_ptr<GLShader> shader(new GLShader);
  bool ok = shader->addShader(GLShader::Fragment, name, n);
  ok = ok && shader->addShader(GLShader::Vertex, name, n);
  ok = ok && shader->link();
  if (ok) {
    GLShader* rv = shader.get();
    shaderCache.emplace(key, std::move(shader));
    return rv;
  }

  return nullptr;
}

GLShader::GLShader()
{
  program = glCreateProgram();
}

GLShader::~GLShader()
{
  glDeleteProgram(program);
  for (std::uint32_t shader : shaders) {
    glDeleteShader(shader);
  }
}

static std::string readFile(const std::string& path)
{
  std::ifstream stream;
  // open at end of file to get size
  stream.open(path, std::ios::in | std::ios::ate);
  if (!stream) {
    // TODO: error
    return std::string();
  }

  auto size = stream.tellg();
  stream.seekg(0);
  std::string buffer(size, '\0');
  stream.read(buffer.data(), size);

  return buffer;
}

bool GLShader::addShader(GLShader::Type type, const std::string& name, int n)
{
  std::string shaderType = type == Fragment ? "fragment" : "vertex";
  std::string filename = std::format("res/{}.{}.glsl", name, shaderType);
  std::string buffer = readFile(filename);
  if (buffer.empty()) {
    std::cerr << "[ERROR] " << filename << ": unable to read file" << std::endl;
    return false;
  }

  int pos = 0;
  while ((pos = buffer.find("#include ")) != std::string::npos) {
    int start = pos;
    pos += sizeof("#include ") - 1; // subtract off null terminator
    int nlPos = buffer.find("\n", pos);
    std::string includePath = buffer.substr(pos, nlPos - pos);
    while (includePath.size() > 2 && includePath.back() == ' ')
      includePath.pop_back();
    if (includePath.size() < 2 || includePath.front() != '"' || includePath.back() != '"') {
      std::cerr << "[ERROR] " << filename << ": Error in #include directive: " << includePath << std::endl;
      return false;
    }
    includePath.pop_back();
    includePath[0] = '/'; // replace quote with slash
    includePath = "res" + includePath;
    std::string src = readFile(includePath);
    if (src.empty()) {
      std::cerr << "[ERROR] " << filename << ": unable to read included file " << includePath << std::endl;
      return false;
    }
    buffer.replace(start, nlPos - start, src);
  }

  pos = 0;
  while ((pos = buffer.find("<N>", pos)) != std::string::npos) {
    buffer.replace(pos, 3, std::to_string(n));
    pos += 3;
  }

  std::uint32_t shader = glCreateShader(type == Fragment ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER);

  glShaderSource(shader, 1, (const char*[]){ buffer.data() }, nullptr);
  if (PipSystem::glError()) {
    glDeleteShader(shader);
    return false;
  }

  glCompileShader(shader);

  GLsizei logSize;
  glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logSize);
  if (logSize) {
    std::string infoLog(logSize, '\0');
    glGetShaderInfoLog(shader, infoLog.size(), nullptr, infoLog.data());
    std::cerr << filename << ": " << infoLog << std::endl;
  }

  if (PipSystem::glError()) {
    glDeleteShader(shader);
    return false;
  }

  shaders.push_back(shader);

  glAttachShader(program, shader);
  return !PipSystem::glError();
}

bool GLShader::link()
{
  glLinkProgram(program);
  return !PipSystem::glError();
}

static GLShader::UseReleaser* currentReleaser = nullptr;

GLShader::UseReleaser::UseReleaser(GLShader* shader)
: shader(shader), doRelease(true)
{
  if (currentReleaser) {
    currentReleaser->doRelease = false;
  }
  currentReleaser = this;
}

GLShader::UseReleaser::UseReleaser(UseReleaser&& other)
: shader(other.shader)
{
  doRelease = other.doRelease;
  other.doRelease = false;
  if (doRelease)
    currentReleaser = this;
}

GLShader::UseReleaser::~UseReleaser()
{
  if (currentReleaser == this)
    currentReleaser = nullptr;
  if (doRelease) {
    glUseProgram(0);
  }
}

GLShader::UseReleaser GLShader::use()
{
  glUseProgram(program);
  return UseReleaser(this);
}

std::unique_ptr<BoundShader> GLShader::bind()
{
  return std::unique_ptr<BoundShader>(new BoundShader(this));
}

BoundShader::BoundShader(GLShader* shader)
: shader(shader)
{
  auto use = shader->use();

  glGenVertexArrays(1, &vao);

  auto program = shader->handle();

  GLint numAttrs, maxLen;
  glGetProgramiv(program, GL_ACTIVE_ATTRIBUTES, &numAttrs);
  glGetProgramiv(program, GL_ACTIVE_ATTRIBUTE_MAX_LENGTH, &maxLen);

  std::vector<GLchar> nameBuf(maxLen);

  GLint _size = 0;
  GLenum _type = 0;
  for (GLint i = 0; i < numAttrs; i++) {
    GLsizei len = 0;
    glGetActiveAttrib(program, i, maxLen, &len, &_size, &_type, nameBuf.data());

    std::string name(reinterpret_cast<char*>(nameBuf.data()), len);
    vertexVars[name] = glGetAttribLocation(program, name.data());
  }

  glGetProgramiv(program, GL_ACTIVE_UNIFORMS, &numAttrs);
  glGetProgramiv(program, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxLen);
  if (maxLen > nameBuf.size())
    nameBuf.resize(maxLen);

  for (GLint i = 0; i < numAttrs; ++i) {
    GLsizei length = 0;
    glGetActiveUniform(program, i, maxLen, &length, &_size, &_type, nameBuf.data());

    std::string name(nameBuf.data(), length);
    uniformVars[name] = glGetUniformLocation(program, name.c_str());
  }
}

BoundShader::~BoundShader()
{
  glDeleteVertexArrays(1, &vao);
}

static BoundShader::UseReleaser* currentBoundReleaser = nullptr;

BoundShader::UseReleaser::UseReleaser(BoundShader* bound, GLShader::UseReleaser&& shaderUse)
: bound(bound), doRelease(true), shaderUse(std::move(shaderUse))
{
  if (currentBoundReleaser) {
    currentBoundReleaser->doRelease = false;
  }
  currentBoundReleaser = this;
}

BoundShader::UseReleaser::UseReleaser(UseReleaser&& other)
: bound(other.bound), shaderUse(std::move(other.shaderUse))
{
  doRelease = other.doRelease;
  other.doRelease = false;
  if (doRelease)
    currentBoundReleaser = this;
}

BoundShader::UseReleaser::~UseReleaser()
{
  if (currentBoundReleaser == this)
    currentBoundReleaser = nullptr;
  if (doRelease) {
    glBindVertexArray(0);
  }
}

BoundShader::UseReleaser BoundShader::use()
{
  for (auto [_, buffer] : vbos) {
    buffer->update();
  }
  auto shaderUse = shader->use();
  glBindVertexArray(vao);
  return UseReleaser(this, std::move(shaderUse));
}

bool BoundShader::bindVBO(const std::string& vertexVar, GLBufferBase* buffer, bool optional)
{
  auto iter = vertexVars.find(vertexVar);
  if (iter == vertexVars.end()) {
    if (optional)
      return true;
    std::cerr << "[WARN] bindVBO: Unknown shader variable " << vertexVar << std::endl;
    return false;
  }
  auto pos = vertexVars[vertexVar];
  bool doRelease = false;
  if (currentBoundReleaser) {
    if (currentBoundReleaser->bound != this) {
      std::cerr << "[WARN] bindVBO: Different shader instance is bound" << std::endl;
      return false;
    }
  } else {
    doRelease = true;
    glBindVertexArray(vao);
  }
  buffer->bind();
  vbos[pos] = buffer;
  glEnableVertexAttribArray(pos);
  glVertexAttribPointer(pos, buffer->elementLength(), buffer->elementType(), GL_FALSE, buffer->strideBytes(), 0);

  if (doRelease)
    glBindVertexArray(0);

  return !PipSystem::glError();
}

std::int32_t BoundShader::uniform(const std::string& name) const
{
  auto iter = uniformVars.find(name);
  if (iter != uniformVars.end())
    return iter->second;
  return -1;
}
