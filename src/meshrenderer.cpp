#include "meshrenderer.h"
#include "glshader.h"
#include "mesh.h"
#include "pipsystem.h"

MeshRenderer::MeshRenderer(Entity* entity, Mesh* mesh)
: Renderer(entity), mesh(mesh)
{
  // initializers only
}

MeshRenderer::MeshRenderer(Entity* entity, const std::string& path)
: Renderer(entity), mesh(Mesh::loadCached(path))
{
  // initializers only
}

void MeshRenderer::setShader(GLShader* shader)
{
  this->shader = shader->bind();
}

void MeshRenderer::onRender()
{
  // If no mesh, or no mesh loaded, don't draw anything
  if (!mesh || !*mesh)
    return;

  if (!shader)
    setShader(GLShader::loadCached("basic"));

  auto u = shader->use();

  glUniformMatrix4fv(shader->uniform("model"), 1, GL_FALSE, entity->transform.matrix());
  glUniformMatrix3fv(shader->uniform("normMtx"), 1, GL_FALSE, entity->transform.normalMatrix());
  PIP->applyCamera(shader.get());
  mesh->draw(shader.get(), "pos", "norm");
}
