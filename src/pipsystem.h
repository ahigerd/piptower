#ifndef PIP_PIPSYSTEM_H
#define PIP_PIPSYSTEM_H

#include <map>
#include <memory>
#include <string>
#include <vector>
#include "geometry.h"

namespace Pip {
class Event;
}

class GLFWwindow;
class GLShader;
class HUDElement;
class Renderer;
class MouseMoveListener;
struct NVGcontext;

class PipSystem
{
public:
  static PipSystem* instance();

  PipSystem();
  ~PipSystem();

  int exec();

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

  GLShader* shader(const std::string& name, int n = 0);

  static bool glError();

private:
  void processEvents();
  void onError(int error, const std::string& desc);

  std::map<std::string, std::unique_ptr<GLShader>> shaders;
  std::vector<Renderer*> renderers;
  std::vector<HUDElement*> huds;
  HUDElement* mouseGrabber;
  GLFWwindow* window;
  NVGcontext* nvgCtx;
  int viewWidth;
  int viewHeight;
  float pixelRatio;
};

#define PIP PipSystem::instance()

#endif
