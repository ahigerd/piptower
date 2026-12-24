#ifndef PIP_PIPSYSTEM_H
#define PIP_PIPSYSTEM_H

#include "handle.h"
#include <chrono>
#include <string>
#include <vector>

namespace Pip {
class Event;
class MouseEvent;
class KeyEvent;
}

class Entity;
class GLFWwindow;
class HUDElement;
class KeyboardListener;
class MeshRenderer;
class MouseButtonListener;
class MouseMoveListener;
class Renderer;
class Scene;
struct NVGcontext;

class PipSystem
{
  friend class HUDElement;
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
  void setCurrentScene(Scene* scene);

  void pushKeyboard(KeyboardListener*);
  void releaseKeyboard(KeyboardListener*);
  KeyboardListener* keyboardFocus() const;

  void pushModal(HUDElement*);
  void releaseModal(HUDElement*);
  HUDElement* activeModal() const;

private:
  void processEvents();
  void postMouseEvent(Pip::MouseEvent* me);
  void postKeyEvent(Pip::KeyEvent* ke);
  void onError(int error, const std::string& desc);

  std::chrono::time_point<std::chrono::steady_clock> frameTimer;
  std::vector<Scene*> scenes;
  std::vector<Handle<Entity>> destroyingEntities;
  std::vector<KeyboardListener*> keyboardStack;
  std::vector<HUDElement*> modalStack;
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
