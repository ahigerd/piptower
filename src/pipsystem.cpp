#include "pipsystem.h"
#include "event.h"
#include "glshader.h"
#include "mousebuttonlistener.h"
#include "mousemovelistener.h"
#include "scene.h"
#include "ecs/hudelement.h"
#include "ecs/meshrenderer.h"
#include "ecs/renderer.h"
#include <GLFW/glfw3.h>
#include <GLES3/gl3.h>
#include <cstdlib>
#include <iostream>

#define NANOVG_GLES3 1
#include "nanovg/nanovg.h"
#include "nanovg/nanovg_gl.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace {

PipSystem* PipSystem_instance = nullptr;
bool PipSystem_isShuttingDown = false;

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

bool PipSystem::isShuttingDown()
{
  return PipSystem_isShuttingDown;
}

PipSystem::PipSystem(const char* windowTitle)
: currentScene(nullptr), lastHover(nullptr), window(nullptr), viewWidth(0), viewHeight(0), windowWidth(0), windowHeight(0), m_shutdown(false)
{
  PipSystem_instance = this;

  std::srand(std::time(nullptr));

  glfwSetErrorCallback([](int error, const char* desc) { PipSystem_instance->onError(error, desc); });

  glfwInit();

  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_STENCIL_BITS, 8);
  const char* title = windowTitle ? windowTitle : "Pip's Tower";
  window = glfwCreateWindow(800, 600, title, nullptr, nullptr);
  glfwMakeContextCurrent(window);
  glfwSetMouseButtonCallback(window, onMouseButton);

  nvgCtx = nvgCreateGLES3(NVG_ANTIALIAS);

  // precache shader
  GLShader::loadCached("basic");
}

PipSystem::~PipSystem()
{
  PipSystem_isShuttingDown = true;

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
  int newWWidth, newWHeight;
  glfwGetWindowSize(window, &newWWidth, &newWHeight);
  int newVWidth, newVHeight;
  glfwGetFramebufferSize(window, &newVWidth, &newVHeight);
  bool resized = newWWidth != windowWidth ||
    newWHeight != windowHeight ||
    newVWidth != viewWidth ||
    newVHeight != viewHeight;
  if (resized) {
    windowWidth = newWWidth;
    windowHeight = newWHeight;
    viewWidth = newVWidth;
    viewHeight = newVHeight;
  }
  if (viewWidth == 0 || viewHeight == 0 || windowWidth == 0 || windowHeight == 0) {
    glfwPollEvents();
    return;
  }

  if (resized) {
    m_pixelRatio = static_cast<float>(viewWidth) / static_cast<float>(windowWidth);
    if (currentScene) {
      currentScene->setViewRect(Pip::RectF(0, 0, windowWidth, windowHeight));
    }
  }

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

  if (currentScene) {
    currentScene->update(deltaTime);
    currentScene->render();
    nvgBeginFrame(nvgCtx, windowWidth, windowHeight, m_pixelRatio);
    currentScene->renderHUD();
    nvgEndFrame(nvgCtx);
  }

  glfwSwapBuffers(window);
  glfwPollEvents();

  std::vector<Handle<Entity>> toDestroy;
  destroyingEntities.swap(toDestroy);
  for (Entity::Handle& handle : toDestroy) {
    if (handle)
      delete handle.get();
  }
}

void PipSystem::remove(Entity* entity)
{
  if (mouseGrabber.get() == entity)
    mouseGrabber.reset();

  for (Scene* scene : scenes) {
    scene->remove(entity);
  }
}

void PipSystem::deleteLater(Entity* entity)
{
  remove(entity);
  destroyingEntities.emplace_back(entity->handle());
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
    Pip::PointF pos = me->pos;
    if (me->type == Pip::Event::MouseDown) {
      Entity* target = mouseGrabber ? mouseGrabber.get() : currentScene->entityAt(pos);
      if (target) {
        Entity* newGrabber = nullptr;
        MouseButtonListener* listener = target->dynamicAncestor<MouseButtonListener>(&newGrabber);
        if (listener) {
          mouseGrabber = newGrabber->handle();
          listener->mouseDownEvent(me);
          return;
        }
      }
    } else if (me->type == Pip::Event::MouseUp) {
      if (mouseGrabber) {
        MouseButtonListener* listener = mouseGrabber->dynamicAncestor<MouseButtonListener>();
        if (listener) {
          listener->mouseUpEvent(me);
        }
      } else {
        Entity* target = currentScene->entityAt(pos);
        MouseButtonListener* listener = target ? target->dynamicAncestor<MouseButtonListener>() : nullptr;
        if (listener) {
          listener->mouseUpEvent(me);
        }
      }
      mouseGrabber.reset();
    } else {
      if (!MouseMoveListener::isMouseTracking() && !mouseGrabber) {
        return;
      }
      for (HUDElement* element : currentScene->hudElements()) {
        Entity* listenerEntity = nullptr;
        MouseMoveListener* listener = element->entity->dynamicAncestor<MouseMoveListener>(&listenerEntity);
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
      HUDElement* hud;
      MeshRenderer* mesh;
      Entity* target = mouseGrabber.get();
      if (target) {
        hud = target->component<HUDElement>();
        mesh = hud ? nullptr : dynamic_cast<MeshRenderer*>(target->component<Renderer>());
      } else {
        hud = currentScene->elementAt(pos);
        mesh = hud ? nullptr : currentScene->meshAt(pos);
        target = hud ? hud->entity : (mesh ? mesh->entity : nullptr);
      }
      Entity* owner = nullptr;
      MouseMoveListener* listener = target ? target->dynamicAncestor<MouseMoveListener>(&owner) : nullptr;
      if (listener && !listener->isTracking() && mouseGrabber != owner) {
        listener = nullptr;
      }
      Entity::Handle hover = owner ? owner->handle() : Entity::Handle();
      if (mesh && lastHover && listener != lastHover) {
        Pip::MouseEvent leaveEvent(Pip::Event::Leave, me->pos.x, me->pos.y);
        MouseMoveListener* l = lastHover;
        lastHover = nullptr;
        l->leaveEvent(&leaveEvent);
      }
      if (!listener || !hover)
        return;
      if (!lastHover) {
        Pip::MouseEvent enterEvent(Pip::Event::Enter, me->pos.x, me->pos.y);
        lastHover = listener;
        listener->enterEvent(&enterEvent);
        if (!hover)
          return;
      }
      listener->mouseMoveEvent(me);
    }
  }
}

void PipSystem::onError(int error, const std::string& desc)
{
  std::cerr << "[ERROR " << error << "] " << desc << std::endl;
}

bool PipSystem::glError(const std::string& context)
{
#ifdef __EMSCRIPTEN__
  return false;
#else
  GLenum err;
  bool hasError = false;
  while ((err = glGetError()) != GL_NO_ERROR) {
    std::cerr << "[ERROR] GL error " << int(err);
    if (!context.empty())
      std::cerr << " in " << context;
    std::cerr << std::endl;
    hasError = true;
  }
  return hasError;
#endif
}

void PipSystem::addScene(Scene* scene)
{
  scenes.push_back(scene);
  if (!currentScene) {
    setCurrentScene(scene);
  }
}

void PipSystem::setCurrentScene(Scene* scene)
{
  currentScene = scene;
  if (!currentScene) {
    if (scenes.empty())
      return;
    currentScene = scenes.back();
  }
  currentScene->setViewRect(Pip::RectF(0, 0, windowWidth, windowHeight));
}
