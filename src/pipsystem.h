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
class MouseMoveListener;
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
  HUDElement* elementAt(const Pip::PointF& pos) const;

  void add(Renderer* hud);
  void remove(Renderer* hud);

  inline int width() const { return viewWidth; }
  inline int height() const { return viewHeight; }
  inline GLFWwindow* glfwWindow() const { return window; }
  inline NVGcontext* nvgContext() const { return nvgCtx; }

  void enableMouseTracking();
  void disableMouseTracking();
  void postEvent(Pip::Event* event);

  static bool glError();

  Transform camera;
  void applyCamera(BoundShader* shader);

private:
  void processEvents();
  void onError(int error, const std::string& desc);

  std::chrono::time_point<std::chrono::steady_clock> frameTimer;
  std::vector<Entity*> entities;
  std::vector<Renderer*> renderers;
  std::vector<HUDElement*> huds;
  HUDElement* mouseGrabber;
  GLFWwindow* window;
  NVGcontext* nvgCtx;
  int viewWidth;
  int viewHeight;
  float pixelRatio;

  Matrix4 viewMatrix;
  Matrix4 projMatrix;
};

#define PIP PipSystem::instance()

#endif
