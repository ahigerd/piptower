#ifndef PIP_RENDERER_H
#define PIP_RENDERER_H

#include "entity.h"
#include <memory>

class BoundShader;
class GLShader;
class Scene;

class Renderer : public Component<Renderer>
{
public:
  enum Pass {
    Shadow,
    Render,
  };

  Renderer(Entity* entity);
  virtual ~Renderer();

  Vector3 origin; // in local coordinates

  void setShader(GLShader* shader);
  std::unique_ptr<BoundShader> shader;
  std::unique_ptr<BoundShader> shadowShader;

  void render(Scene* scene, Pass pass);

  bool isDisabled() const;
  void setDisabled(bool disable);

protected:
  virtual void onRender(Scene*, BoundShader*) = 0;

private:
  bool disabled;
};

#endif
