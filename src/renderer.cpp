#include "renderer.h"
#include "pipsystem.h"

Renderer::Renderer(Entity* entity)
: Component(entity)
{
  // initializers only
}

Renderer::~Renderer()
{
  PIP->remove(this);
}

void Renderer::render()
{
  onRender();
}
