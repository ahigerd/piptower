#include "pipsystem.h"
#include "event.h"
#include "glshader.h"
#include "hudelement.h"
#include "meshrenderer.h"
#include "mousebuttonlistener.h"
#include "mousemovelistener.h"
#include "renderer.h"
#include "scene.h"
#include <GLFW/glfw3.h>
#include <GLES3/gl3.h>
#include <cstdlib>
#include <iostream>
#include "dieentity.h"

#define NANOVG_GLES3 1
#include "nanovg/nanovg.h"
#include "nanovg/nanovg_gl.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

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
    double x, y;
    glfwGetCursorPos(PIP->glfwWindow(), &x, &y);
    event.pos.x = x;
    event.pos.y = y;
    PipSystem_instance->postEvent(&event);
  }
}

}

PipSystem* PipSystem::instance()
{
  return PipSystem_instance;
}

PipSystem::PipSystem()
: mouseGrabber(nullptr), lastHover(nullptr), window(nullptr), viewWidth(0), viewHeight(0), windowWidth(0), windowHeight(0)
{
  PipSystem_instance = this;

  std::srand(std::time(nullptr));

  glfwSetErrorCallback([](int error, const char* desc) { PipSystem_instance->onError(error, desc); });

  glfwInit();

  glfwWindowHint(GLFW_SAMPLES, 4);
  window = glfwCreateWindow(800, 600, "Pip's Tower", nullptr, nullptr);
  glfwMakeContextCurrent(window);
  glfwSetMouseButtonCallback(window, onMouseButton);

  nvgCtx = nvgCreateGLES3(NVG_ANTIALIAS);

  // precache shader
  GLShader::loadCached("basic");

  currentScene = new Scene();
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
  frameTimer = std::chrono::steady_clock::now();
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
  glfwGetWindowSize(window, &windowWidth, &windowHeight);
  int newWidth, newHeight;
  glfwGetFramebufferSize(window, &newWidth, &newHeight);
  if (newWidth != viewWidth || newHeight != viewHeight) {
    viewWidth = newWidth;
    viewHeight = newHeight;
    currentScene->onResize(viewWidth, viewHeight);
  }
  if (viewWidth == 0 || viewHeight == 0 || windowWidth == 0 || windowHeight == 0) {
    glfwPollEvents();
    return;
  }
  pixelRatio = static_cast<float>(viewWidth) / static_cast<float>(windowWidth);

  glViewport(0, 0, viewWidth, viewHeight);
  glEnable(GL_CULL_FACE);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  auto lastFrame = frameTimer;
  frameTimer = std::chrono::steady_clock::now();
  std::chrono::duration<float> duration = frameTimer - lastFrame;
  float deltaTime = duration.count();

  for (Entity* entity : currentScene->entities()) {
    entity->update(deltaTime);
  }

  currentScene->updateCamera();
  for (Renderer* renderer : currentScene->renderers()) {
    renderer->render();
  }

  nvgBeginFrame(nvgCtx, windowWidth, windowHeight, pixelRatio);
  for (HUDElement* element : currentScene->hudElements()) {
    element->render();
  }
  nvgEndFrame(nvgCtx);

  glfwSwapBuffers(window);
  glfwPollEvents();
}

void PipSystem::remove(Entity* entity)
{
  for (Scene* scene : scenes) {
    scene->remove(entity);
  }
}

Pip::PointF PipSystem::viewPointToScreen(const Pip::PointF& pos) const
{
  float x = (pos.x + 1.0f) * 0.5f * windowWidth;
  float y = (1.0f - pos.y) * 0.5f * windowHeight;
  return Pip::PointF(x, y);
}

Pip::PointF PipSystem::screenPointToView(const Pip::PointF& pos) const
{
  float x = (pos.x / windowWidth) * 2 - 1;
  float y = -(pos.y / windowHeight) * 2 + 1;
  return Pip::PointF(x, y);
}

Pip::Ray PipSystem::screenPointToRay(const Pip::PointF& pos) const
{
  return currentScene->viewPointToRay(screenPointToView(pos));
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
  if (!currentScene || !event)
    return;

  if (event->isMouse()) {
    Pip::MouseEvent* me = static_cast<Pip::MouseEvent*>(event);
    Pip::PointF pos = screenPointToView(me->pos);
    if (me->type == Pip::Event::MouseDown) {
      Entity* target = mouseGrabber ? mouseGrabber : currentScene->entityAt(pos);
      if (target) {
        MouseButtonListener* listener = target->component<MouseButtonListener>();
        if (listener) {
          listener->mouseDownEvent(me);
          mouseGrabber = target;
        }
      }
    } else if (me->type == Pip::Event::MouseUp) {
      if (mouseGrabber) {
        MouseButtonListener* listener = mouseGrabber->component<MouseButtonListener>();
        if (listener) {
          listener->mouseUpEvent(me);
        }
      } else {
        Entity* target = currentScene->entityAt(pos);
        if (target) {
          MouseButtonListener* listener = target->component<MouseButtonListener>();
          if (listener) {
            listener->mouseUpEvent(me);
          }
        }
      }
      mouseGrabber = nullptr;
    } else {
      for (HUDElement* element : currentScene->hudElements()) {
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
      Entity* target = currentScene->entityAt(pos);
      if (!target)
        return;
      if (lastHover && target != lastHover) {
        MouseMoveListener* listener = lastHover->component<MouseMoveListener>();
        Pip::MouseEvent leaveEvent(Pip::Event::Leave, me->pos.x, me->pos.y);
        listener->leaveEvent(&leaveEvent);
        lastHover = nullptr;
      }
      MeshRenderer* mesh = dynamic_cast<MeshRenderer*>(target->component<Renderer>());
      MouseMoveListener* listener = target->component<MouseMoveListener>();
      if (!listener)
        return;
      if (mesh && !lastHover) {
        if (listener) {
          Pip::MouseEvent enterEvent(Pip::Event::Enter, me->pos.x, me->pos.y);
          listener->enterEvent(&enterEvent);
          lastHover = target;
        }
      }
      listener->mouseMoveEvent(me);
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
