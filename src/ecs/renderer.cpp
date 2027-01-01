#include "renderer.h"
#include "glshader.h"
#include "pipsystem.h"
#include "scene.h"
#include "texturebuffer.h"
#include <GLES3/gl3.h>

Renderer::Renderer(Entity* entity)
: Component(entity), uniformParent(nullptr)
{
  // initializers only
}

Renderer::~Renderer()
{
  // no-op
}

void Renderer::setShader(const std::string& name)
{
  setShader(GLShader::loadCached(name));
}

void Renderer::setShader(GLShader* _shader)
{
  shader = _shader;
}

void Renderer::render(Scene* scene, Pass pass)
{
  if (disabled || entity->isDisabled()) {
    return;
  }

  GLShader* s = nullptr;
  if (pass == Shadow) {
    if (!shadowShader)
      shadowShader = GLShader::loadCached("shadow");
    s = shadowShader;
  } else if (pass == Outline) {
    if (!isOutlined())
      return;
    s = outlineShader;
  } else if (pass == OutlineMask) {
    if (!isParentOutlined())
      return;
    static GLShader* outlineMaskShader = GLShader::loadCached("outline-mask");
    s = outlineMaskShader;
  } else {
    if (!shader)
      setShader(GLShader::loadCached("basic"));
    s = shader;
  }

  auto u = s->use();
  s->setUniform<glUniformMatrix4fv>("model", 1, GL_FALSE, entity->transform.matrix(origin));
  s->setUniform<glUniformMatrix4fv>("light", 1, GL_FALSE, scene->lightMatrix);
  if (pass != Shadow)
    scene->applyCamera(s);
  if (pass == Outline) {
    static GLuint emptyVAO = 0;
    if (!emptyVAO)
      glGenVertexArrays(1, &emptyVAO);
    glBindVertexArray(emptyVAO);
    s->setUniform<glUniform4fv>("color", 1, outlineColor);
    onRenderOutline(scene, s);
    glBindVertexArray(0);
  } else {
    onRender(scene, s);
  }
}

Pip::RectF Renderer::screenRect() const
{
  // default implementation doesn't declare a screen rect
  return Pip::RectF();
}

bool Renderer::isDisabled() const
{
  return disabled;
}

void Renderer::setDisabled(bool disable)
{
  disabled = disable;
}

bool Renderer::isOutlined() const
{
  return bool(outlineShader) && outlineColor.w() > 0;
}

bool Renderer::isParentOutlined() const
{
  if (isOutlined()) {
    return true;
  }
  auto parent = entity->parent();
  if (!parent) {
    return false;
  }
  Renderer* r = parent->component<Renderer>();
  if (!r) {
    return false;
  }
  return r->isParentOutlined();
}

void Renderer::inheritUniforms(Renderer* parent)
{
  uniformParent = parent;
}

void Renderer::setUniform(const std::string& name, float value)
{
  uniformSetters[name] = [value](GLShader* s, const std::string& n) { s->setUniform<glUniform1f>(n, value); };
}

void Renderer::setUniform(const std::string& name, TextureBuffer* texture, int unit)
{
  uniformSetters[name] = [texture, unit](GLShader* s, const std::string& n) {
    texture->bind(GL_TEXTURE0 + unit);
    s->setUniform<glUniform1i>(n, unit);
  };
}

void Renderer::setUniform(const std::string& name, const Matrix2& matrix)
{
  uniformSetters[name] = [matrix](GLShader* s, const std::string& n) { s->setUniform<glUniformMatrix2fv>(n, 1, GL_FALSE, matrix); };
}

void Renderer::setUniform(const std::string& name, const Matrix3& matrix)
{
  uniformSetters[name] = [matrix](GLShader* s, const std::string& n) { s->setUniform<glUniformMatrix3fv>(n, 1, GL_FALSE, matrix); };
}

void Renderer::setUniform(const std::string& name, const Matrix4& matrix)
{
  uniformSetters[name] = [matrix](GLShader* s, const std::string& n) { s->setUniform<glUniformMatrix4fv>(n, 1, GL_FALSE, matrix); };
}

void Renderer::setUniform(const std::string& name, const Vector2& vec)
{
  uniformSetters[name] = [vec](GLShader* s, const std::string& n) { s->setUniform<glUniform2f>(n, vec.x(), vec.y()); };
}

void Renderer::setUniform(const std::string& name, const Vector3& vec)
{
  uniformSetters[name] = [vec](GLShader* s, const std::string& n) { s->setUniform<glUniform3f>(n, vec.x(), vec.y(), vec.z()); };
}

void Renderer::setUniform(const std::string& name, const Vector4& vec)
{
  uniformSetters[name] = [vec](GLShader* s, const std::string& n) { s->setUniform<glUniform4f>(n, vec.x(), vec.y(), vec.z(), vec.w()); };
}

void Renderer::resetUniform(const std::string& name)
{
  uniformSetters.erase(name);
}

void Renderer::setUniforms(GLShader* shader)
{
  if (uniformParent) {
    uniformParent->setUniforms(shader);
  }
  for (const auto& [name, func] : uniformSetters) {
    func(shader, name);
  }
}
