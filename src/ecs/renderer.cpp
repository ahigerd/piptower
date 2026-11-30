#include "renderer.h"
#include "glshader.h"
#include "pipsystem.h"
#include "scene.h"

Renderer::Renderer(Entity* entity)
: Component(entity), disabled(false)
{
  // initializers only
}

Renderer::~Renderer()
{
  // no-op
}

void Renderer::setShader(GLShader* _shader)
{
  shader = _shader->bind();
}

void Renderer::render(Scene* scene, Pass pass)
{
  if (disabled || entity->isDisabled()) {
    return;
  }

  BoundShader* s = nullptr;
  if (pass == Shadow) {
    if (!shadowShader)
      shadowShader = GLShader::loadCached("shadow")->bind();
    s = shadowShader.get();
  } else {
    if (!shader)
      setShader(GLShader::loadCached("basic"));
    s = shader.get();
  }

  auto u = s->use();
  glUniformMatrix4fv(s->uniform("model"), 1, GL_FALSE, entity->transform.matrix(origin));
  glUniformMatrix4fv(s->uniform("light"), 1, GL_FALSE, scene->lightMatrix);
  if (pass != Shadow)
    scene->applyCamera(shader.get());
  onRender(scene, s);
}

bool Renderer::isDisabled() const
{
  return disabled;
}

void Renderer::setDisabled(bool disable)
{
  disabled = disable;
}
