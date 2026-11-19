#ifndef PIP_PIPSYSTEM_H
#define PIP_PIPSYSTEM_H

#include <chrono>
#include <string>
#include <vector>
#include "geometry.h"
#include "transform.h"

namespace Pip {
class Event;
}

class BoundShader;
class Entity;
class GLFWwindow;
class HUDElement;
class MeshRenderer;
class Renderer;
struct NVGcontext;

class PipSystem
{
public:
  static PipSystem* instance();

  PipSystem();
  ~PipSystem();

  int exec();

  void add(Entity* entity);
  void remove(Entity* entity);

  void add(HUDElement* hud);
  void remove(HUDElement* hud);

  void add(Renderer* hud);
  void remove(Renderer* hud);

  Pip::Ray screenPointToRay(const Pip::PointF& pos) const;
  HUDElement* elementAt(const Pip::PointF& pos) const;
  MeshRenderer* meshAt(const Pip::PointF& pos) const;
  Entity* entityAt(const Pip::PointF& pos) const;

  inline int width() const { return windowWidth; }
  inline int height() const { return windowHeight; }
  inline GLFWwindow* glfwWindow() const { return window; }
  inline NVGcontext* nvgContext() const { return nvgCtx; }

  void enableMouseTracking();
  void disableMouseTracking();
  void postEvent(Pip::Event* event);

  static bool glError();

  Transform camera;
  Matrix4 cameraMatrix() const;
  void applyCamera(BoundShader* shader);

private:
  void processEvents();
  void recalcProj();
  void onError(int error, const std::string& desc);

  std::chrono::time_point<std::chrono::steady_clock> frameTimer;
  std::vector<Entity*> entities;
  std::vector<Renderer*> renderers;
  std::vector<HUDElement*> huds;
  Entity* mouseGrabber;
  Entity* lastHover;
  GLFWwindow* window;
  NVGcontext* nvgCtx;
  int viewWidth;
  int viewHeight;
  int windowWidth;
  int windowHeight;
  float pixelRatio;

  Matrix4 viewMatrix;
  Matrix4 projMatrix;
  Matrix4 vpMatrix;
};

#define PIP PipSystem::instance()

#endif
