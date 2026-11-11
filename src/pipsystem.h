#ifndef PIP_PIPSYSTEM_H
#define PIP_PIPSYSTEM_H

#include <vector>
#include "graphics.h"

namespace Pip {
class Event;
}

class GLFWwindow;
class HUDElement;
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

  inline GLFWwindow* glfwWindow() const { return window; }
  inline NVGcontext* nvgContext() const { return nvgCtx; }

  void enableMouseTracking();
  void disableMouseTracking();
  void postEvent(Pip::Event* event);

private:
  void processEvents();

  std::vector<HUDElement*> huds;
  HUDElement* mouseGrabber;
  GLFWwindow* window;
  NVGcontext* nvgCtx;
};

#endif
