#include "renderer.h"
#include "pipsystem.h"

Renderer::Renderer(Entity* entity)
: Component(entity)
{
  // initializers only
}

Renderer::~Renderer()
{
  // no-op
}

void Renderer::render(Scene* scene)
{
  onRender(scene);
}
