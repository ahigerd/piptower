#ifndef PIP_RENDERER_H
#define PIP_RENDERER_H

#include "entity.h"

class Scene;

class Renderer : public Component<Renderer>
{
public:
  Renderer(Entity* entity);
  virtual ~Renderer();

  void render(Scene* scene);

protected:
  virtual void onRender(Scene*) = 0;
};

#endif
