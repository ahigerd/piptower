#include "pipsystem.h"
#include "hudelement.h"
#include "renderer.h"
#include "mousemovelistener.h"
#include "event.h"
#include <GLFW/glfw3.h>
#include <GLES3/gl3.h>
#include <algorithm>
#include <iostream>

#define NANOVG_GLES3_IMPLEMENTATION
#include "nanovg/nanovg.h"
#include "nanovg/nanovg_gl.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

class HelloHUD : public HUDElement, MouseMoveListener
{
public:
  HelloHUD(const Pip::RectF& rect = Pip::RectF(), HUDElement* parent = nullptr)
  : HUDElement(rect, parent), font("NotoSans-Regular", 16),
    MouseMoveListener(this)
  {
    float x0 = ::rand() % 200;
    float y0 = ::rand() % 200;
    path.moveTo(x0, y0);
    for (int i = 0; i < 10; i++) {
      path.lineTo(::rand() % 200, ::rand() % 200);
    }
    path.lineTo(x0, y0);
  }

  Pip::Font font;
  Pip::Path path;
  Pip::PointF mousePos;
  bool mouseIsDown = false;

  virtual void mouseDownEvent(Pip::MouseEvent* event) override
  {
    mouseIsDown = true;
  }

  virtual void mouseUpEvent(Pip::MouseEvent* event) override
  {
    mouseIsDown = false;
  }

  virtual void mouseMoveEvent(Pip::MouseEvent* event) override
  {
    mousePos = event->pos;
  }

  virtual void onRender() override
  {
    font.makeCurrent();
    setFillStyle(nvgRGBA(233, 134, 36, 255));
    setTextAlign(NVG_ALIGN_LEFT | NVG_ALIGN_TOP);

    drawTextBox("Hello,\nworld!", windowBounds());

    path.apply(windowOffset());
    stroke();
    if (containsMouse())
      fill();

    if (mouseIsDown)
      setFillStyle(nvgRGBA(255, 0, 0, 255));
    else
      setFillStyle(nvgRGBA(0, 255, 0, 255));
    Pip::Path circle;
    circle.circle(mousePos, 10);
    circle.apply(Pip::PointF());
    fill();
  }
};

namespace {

PipSystem* PipSystem_instance = nullptr;

void onMouseMove(GLFWwindow*, double x, double y)
{
  if (PipSystem_instance) {
    Pip::MouseEvent event(Pip::Event::MouseMove, x, y);
    PipSystem_instance->postEvent(&event);
  }
}

void onMouseButton(GLFWwindow*, int button, int action, int mods)
{
  if (PipSystem_instance) {
    Pip::MouseEvent event(action == GLFW_PRESS ? Pip::Event::MouseDown : Pip::Event::MouseUp, button, mods);
    PipSystem_instance->postEvent(&event);
  }
}

}

PipSystem* PipSystem::instance()
{
  return PipSystem_instance;
}

PipSystem::PipSystem()
: mouseGrabber(nullptr), window(nullptr)
{
  PipSystem_instance = this;

  glfwSetErrorCallback([](int error, const char* desc) { PipSystem_instance->onError(error, desc); });

  glfwInit();

  window = glfwCreateWindow(800, 600, "Pip's Tower", nullptr, nullptr);
  glfwMakeContextCurrent(window);
  glfwSetMouseButtonCallback(window, onMouseButton);

  glfwGetWindowContentScale(window, &pixelRatio, nullptr);

  nvgCtx = nvgCreateGLES3(NVG_ANTIALIAS);

  HelloHUD* h1 = new HelloHUD(Pip::RectF(50, 50, 100, 100));
  HelloHUD* h2 = new HelloHUD(Pip::RectF(50, 50, 100, 100), h1);
  add(h1);
  add(h2);
}

PipSystem::~PipSystem()
{
  nvgDeleteGLES3(nvgCtx);
  nvgCtx = nullptr;

  glfwDestroyWindow(window);
  glfwTerminate();

  PipSystem_instance = nullptr;
}

int PipSystem::exec()
{
#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop_arg(
    [](void* self){ reinterpret_cast<PipSystem*>(self)->processEvents(); },
    this,
    0,    // sync to requestAnimationFrame()
    true  // simulate infinite loop
  );
#else
  while (!glfwWindowShouldClose(window)) {
    processEvents();
  }
#endif
  return 0;
}

void PipSystem::processEvents()
{
  glfwGetFramebufferSize(window, &viewWidth, &viewHeight);

  glViewport(0, 0, viewWidth, viewHeight);
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT);

  for (Renderer* renderer : renderers) {
    renderer->render();
  }

  nvgBeginFrame(nvgCtx, viewWidth, viewHeight, pixelRatio);

  for (HUDElement* element : huds) {
    element->render();
  }

  nvgEndFrame(nvgCtx);

  glfwSwapBuffers(window);
  glfwPollEvents();
}

void PipSystem::add(HUDElement* hud)
{
  huds.push_back(hud);
}

void PipSystem::remove(HUDElement* hud)
{
  auto iter = std::find(huds.begin(), huds.end(), hud);
  if (iter != huds.end())
    huds.erase(iter);
}

void PipSystem::add(Renderer* renderer)
{
  renderers.push_back(renderer);
}

void PipSystem::remove(Renderer* renderer)
{
  auto iter = std::find(renderers.begin(), renderers.end(), renderer);
  if (iter != renderers.end())
    renderers.erase(iter);
}

HUDElement* PipSystem::elementAt(const Pip::PointF& pos) const
{
  int zLevel = -1;
  HUDElement* target = nullptr;
  for (HUDElement* child : huds) {
    if (!child->windowBounds().contains(pos)) {
      continue;
    }
    int childZLevel = 0;
    HUDElement* p = child->parent();
    while (p) {
      ++childZLevel;
      p = p->parent();
    }
    if (childZLevel > zLevel) {
      zLevel = childZLevel;
      target = child;
    }
  }
  return target;
}

void PipSystem::enableMouseTracking()
{
  glfwSetCursorPosCallback(window, onMouseMove);
}

void PipSystem::disableMouseTracking()
{
  glfwSetCursorPosCallback(window, nullptr);
}

void PipSystem::postEvent(Pip::Event* event)
{
  if (event->isMouse()) {
    Pip::MouseEvent* me = static_cast<Pip::MouseEvent*>(event);
    if (me->type == Pip::Event::MouseDown) {
      HUDElement* target = elementAt(me->pos);
      if (target) {
        target->mouseDownEvent(me);
        mouseGrabber = target;
      }
    } else if (me->type == Pip::Event::MouseUp) {
      if (mouseGrabber) {
        mouseGrabber->mouseUpEvent(me);
      } else {
        HUDElement* target = elementAt(me->pos);
        if (target) {
          target->mouseUpEvent(me);
        }
      }
      mouseGrabber = nullptr;
    } else {
      for (HUDElement* element : huds) {
        MouseMoveListener* listener = element->component<MouseMoveListener>();
        if (!listener)
          continue;
        bool contains = element->windowBounds().contains(me->pos);
        if (contains) {
          if (!listener->m_containsMouse) {
            listener->m_containsMouse = true;
            Pip::MouseEvent enterEvent(Pip::Event::Enter, me->pos.x, me->pos.y);
            listener->enterEvent(&enterEvent);
          }
        } else if (listener->m_containsMouse) {
          listener->m_containsMouse = false;
          Pip::MouseEvent leaveEvent(Pip::Event::Leave, me->pos.x, me->pos.y);
          listener->leaveEvent(&leaveEvent);
        }
      }
      HUDElement* target = elementAt(me->pos);
      if (target) {
        MouseMoveListener* listener = target->component<MouseMoveListener>();
        if (listener) {
          listener->mouseMoveEvent(me);
        }
      }
    }
  }
}

void PipSystem::onError(int error, const std::string& desc)
{
  std::cerr << "[ERROR " << error << "] " << desc << std::endl;
}

bool PipSystem::glError()
{
  GLenum err;
  bool hasError = false;
  while ((err = glGetError()) != GL_NO_ERROR) {
    std::cerr << "[ERROR] GL error " << int(err) << std::endl;
    hasError = true;
  }
  return hasError;
}
