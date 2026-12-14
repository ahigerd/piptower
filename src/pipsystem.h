#ifndef PIP_PIPSYSTEM_H
#define PIP_PIPSYSTEM_H

#include "handle.h"
#include <chrono>
#include <string>
#include <vector>

namespace Pip {
class Event;
}

class Entity;
class GLFWwindow;
class HUDElement;
class MeshRenderer;
class MouseMoveListener;
class Renderer;
class Scene;
struct NVGcontext;

class PipSystem
{
  friend class MouseMoveListener;
  friend class Scene;
public:
  static PipSystem* instance();

  PipSystem(const char* windowTitle = nullptr);
  ~PipSystem();

  int exec();
  static bool isShuttingDown();

  void remove(Entity* entity);
  void deleteLater(Entity* entity);

  inline int width() const { return windowWidth; }
  inline int height() const { return windowHeight; }
  inline float pixelRatio() const { return m_pixelRatio; }
  inline GLFWwindow* glfwWindow() const { return window; }
  inline NVGcontext* nvgContext() const { return nvgCtx; }

  void enableMouseTracking();
  void disableMouseTracking();
  void postEvent(Pip::Event* event);

  static bool glError(const std::string& context = std::string());

  Scene* currentScene;
  void addScene(Scene* scene);
  void setCurrentScene(Scene* scene);

private:
  void processEvents();
  void onError(int error, const std::string& desc);

  std::chrono::time_point<std::chrono::steady_clock> frameTimer;
  std::vector<Scene*> scenes;
  std::vector<Handle<Entity>> destroyingEntities;
  Handle<Entity> mouseGrabber;
  MouseMoveListener* lastHover;
  GLFWwindow* window;
  NVGcontext* nvgCtx;
  int viewWidth;
  int viewHeight;
  int windowWidth;
  int windowHeight;
  float m_pixelRatio;
  bool m_shutdown;
};

#define PIP PipSystem::instance()

#endif
