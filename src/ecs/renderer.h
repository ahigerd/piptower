#ifndef PIP_RENDERER_H
#define PIP_RENDERER_H

#include "entity.h"

class BoundShader;
class GLShader;
class Scene;

class Renderer : public Component<Renderer>
{
public:
  enum Pass {
    Shadow,
    Render,
    OutlineMask,
    Outline,
  };

  Renderer(Entity* entity);
  virtual ~Renderer();

  Vector3 origin; // in local coordinates

  void setShader(GLShader* shader);
  BoundShader* shader = nullptr;
  BoundShader* shadowShader = nullptr;
  BoundShader* outlineShader = nullptr;

  void render(Scene* scene, Pass pass);

  bool isDisabled() const;
  void setDisabled(bool disable);

  virtual bool isOutlined() const;
  Vector4 outlineColor;

protected:
  virtual void onRender(Scene*, BoundShader*) = 0;
  virtual void onRenderOutline(Scene*, BoundShader*) = 0;

private:
  bool disabled = false;
};

#endif
