#ifndef PIP_RENDERER_H
#define PIP_RENDERER_H

#include "entity.h"

class Renderer : public Component<Renderer>
{
public:
  Renderer(Entity* entity);
  virtual ~Renderer();

  void render();

protected:
  virtual void onRender() = 0;
};

#endif
