#ifndef PIP_MESHRENDERER_H
#define PIP_MESHRENDERER_H

#include "renderer.h"
#include <memory>

class BoundShader;
class GLShader;
class Mesh;

class MeshRenderer : public Renderer
{
public:
  MeshRenderer(Entity* entity, Mesh* mesh = nullptr);
  MeshRenderer(Entity* entity, const std::string& path);

  void setShader(GLShader* shader);

  Mesh* mesh;
  std::unique_ptr<BoundShader> shader;

protected:
  void onRender();
};

#endif
