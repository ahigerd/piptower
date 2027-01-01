#ifndef PIP_RENDERER_H
#define PIP_RENDERER_H

#include "entity.h"
#include <functional>
#include <map>

class GLShader;
class Scene;
class TextureBuffer;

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

  void setShader(const std::string& name);
  void setShader(GLShader* shader);
  GLShader* shader = nullptr;
  GLShader* shadowShader = nullptr;
  GLShader* outlineShader = nullptr;

  void render(Scene* scene, Pass pass);

  virtual Pip::RectF screenRect() const;

  bool isDisabled() const;
  void setDisabled(bool disable);

  virtual bool isOutlined() const;
  bool isParentOutlined() const;
  Vector4 outlineColor;
  std::uint8_t outlineIndex = 1;

  void inheritUniforms(Renderer* parent);
  void setUniform(const std::string& name, float value);
  void setUniform(const std::string& name, const Vector2& vec);
  void setUniform(const std::string& name, const Vector3& vec);
  void setUniform(const std::string& name, const Vector4& vec);
  void setUniform(const std::string& name, const Matrix2& matrix);
  void setUniform(const std::string& name, const Matrix3& matrix);
  void setUniform(const std::string& name, const Matrix4& matrix);
  void setUniform(const std::string& name, TextureBuffer* texture, int unit = 0);
  void resetUniform(const std::string& name);

protected:
  virtual void onRender(Scene*, GLShader*) = 0;
  virtual void onRenderOutline(Scene*, GLShader*) = 0;
  void setUniforms(GLShader* shader);

  Renderer* uniformParent;
  std::map<std::string, std::function<void(GLShader*, const std::string&)>> uniformSetters;

private:
  bool disabled = false;
};

#endif
