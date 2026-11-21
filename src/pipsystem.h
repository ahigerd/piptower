#ifndef PIP_PIPSYSTEM_H
#define PIP_PIPSYSTEM_H

#include <chrono>
#include <string>
#include <vector>
#include "geometry.h"

namespace Pip {
class Event;
}

class BoundShader;
class Entity;
class GLFWwindow;
class HUDElement;
class MeshRenderer;
class Renderer;
class Scene;
struct NVGcontext;

class PipSystem
{
  friend class Scene;
public:
  static PipSystem* instance();

  PipSystem();
  ~PipSystem();

  int exec();

  void remove(Entity* entity);

  inline int width() const { return windowWidth; }
  inline int height() const { return windowHeight; }
  inline GLFWwindow* glfwWindow() const { return window; }
  inline NVGcontext* nvgContext() const { return nvgCtx; }

  Pip::PointF viewPointToScreen(const Pip::PointF& pos) const;
  Pip::PointF screenPointToView(const Pip::PointF& pos) const;
  Pip::Ray screenPointToRay(const Pip::PointF& pos) const;

  void enableMouseTracking();
  void disableMouseTracking();
  void postEvent(Pip::Event* event);

  static bool glError();

  Scene* currentScene;

private:
  void processEvents();
  void onError(int error, const std::string& desc);

  std::chrono::time_point<std::chrono::steady_clock> frameTimer;
  std::vector<Scene*> scenes;
  Entity* mouseGrabber;
  Entity* lastHover;
  GLFWwindow* window;
  NVGcontext* nvgCtx;
  int viewWidth;
  int viewHeight;
  int windowWidth;
  int windowHeight;
  float pixelRatio;
};

#define PIP PipSystem::instance()

#endif
