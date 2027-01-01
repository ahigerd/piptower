#include "pipsystem.h"
#include "event.h"
#include "glshader.h"
#include "keyboardlistener.h"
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
bool PipSystem_isShuttingDown = true;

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

void onKeyEvent(GLFWwindow*, int key, int scancode, int action, int mods)
{
  if (PipSystem_instance) {
    Pip::Event::Type eventType;
    switch (action) {
    case GLFW_PRESS:
      eventType = Pip::Event::KeyPress;
      break;
    case GLFW_RELEASE:
      eventType = Pip::Event::KeyRelease;
      break;
    case GLFW_REPEAT:
      eventType = Pip::Event::KeyRepeat;
      break;
    default:
      // unknown event, discard
      return;
    }
    Pip::KeyEvent event(eventType, key, scancode, mods);
    PipSystem_instance->postEvent(&event);
  }
}

void onCharEvent(GLFWwindow*, unsigned int codepoint)
{
  if (PipSystem_instance) {
    Pip::KeyEvent event(Pip::Event::KeyType, codepoint, -1, 0);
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
  PipSystem_isShuttingDown = false;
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
  glfwSetKeyCallback(window, onKeyEvent);
  glfwSetCharCallback(window, onCharEvent);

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
    0,     // sync to requestAnimationFrame()
    false  // don't simulate infinite loop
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
  if (deltaTime > 0.05f) {
    // if more than 50ms between frames, lag instead of going crazy
    deltaTime = 0.05f;
  }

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

void PipSystem::postMouseEvent(Pip::MouseEvent* me)
{
  Pip::PointF pos = me->pos;
  if (me->type == Pip::Event::MouseDown) {
    Entity* target = mouseGrabber ? mouseGrabber.get() : currentScene->entityAt(pos);
    MouseButtonListener* listener = nullptr;
    Entity* newGrabber = nullptr;
    if (target) {
      listener = target->dynamicAncestor<MouseButtonListener>(&newGrabber);
    } else {
      HUDElement* m = activeModal();
      if (m) {
        listener = m->entity->dynamicAncestor<MouseButtonListener>(&newGrabber);
      }
    }
    if (listener) {
      mouseGrabber = newGrabber->handle();
      listener->mouseDownEvent(me);
      return;
    }
  } else if (me->type == Pip::Event::MouseUp) {
    MouseButtonListener* listener = nullptr;
    if (mouseGrabber) {
      listener = mouseGrabber->dynamicAncestor<MouseButtonListener>();
    } else {
      Entity* target = currentScene->entityAt(pos);
      listener = target ? target->dynamicAncestor<MouseButtonListener>() : nullptr;
      if (!listener) {
        HUDElement* m = activeModal();
        if (m) {
          listener = m->entity->dynamicAncestor<MouseButtonListener>();
        }
      }
    }
    if (listener) {
      listener->mouseUpEvent(me);
    }
    mouseGrabber.reset();
  } else {
    if (!MouseMoveListener::isMouseTracking() && !mouseGrabber) {
      return;
    }
    for (HUDElement* element : currentScene->hudElements()) {
      if (!element->isVisible())
        continue;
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
      if (hud && !hud->isVisible())
        hud = nullptr;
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
    if (lastHover && listener != lastHover) {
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

void PipSystem::postKeyEvent(Pip::KeyEvent* ke)
{
  KeyboardListener* l = keyboardFocus();
  if (!l)
    return;

  if (ke->type == Pip::Event::KeyType)
    l->typeEvent(ke);
  else if (ke->type == Pip::Event::KeyRelease)
    l->keyReleaseEvent(ke);
  else
    l->keyPressEvent(ke);
}

void PipSystem::postEvent(Pip::Event* event)
{
  if (!currentScene || !event)
    return;

  try {
    if (event->isMouse()) {
      Pip::MouseEvent* me = static_cast<Pip::MouseEvent*>(event);
      postMouseEvent(me);
    } else if (event->isKeyboard()) {
      Pip::KeyEvent* me = static_cast<Pip::KeyEvent*>(event);
      postKeyEvent(me);
    }
  } catch (std::exception& e) {
    std::cerr << "[ERR] Unhandled exception in postEvent: " << e.what() << std::endl;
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

void PipSystem::pushKeyboard(KeyboardListener* kbd)
{
  if (keyboardFocus() != kbd)
    keyboardStack.push_back(kbd);
}

void PipSystem::releaseKeyboard(KeyboardListener* kbd)
{
  std::erase_if(keyboardStack, [kbd](KeyboardListener* e) { return e == kbd; });
}

KeyboardListener* PipSystem::keyboardFocus() const
{
  if (keyboardStack.empty())
    return nullptr;
  KeyboardListener* focus = keyboardStack.back();
  Entity* focusEntity = dynamic_cast<Entity*>(focus);
  if (focusEntity && activeModal()) {
    HUDElement* e = focusEntity->dynamicAncestor<HUDElement>();
    if (!e || !e->hasParent(activeModal()) || !e->isVisible()) {
      return nullptr;
    }
  }
  return focus;
}

void PipSystem::pushModal(HUDElement* modal)
{
  modalStack.push_back(modal);
}

void PipSystem::releaseModal(HUDElement* modal)
{
  std::erase_if(modalStack, [modal](HUDElement* e) { return e == modal; });
}

HUDElement* PipSystem::activeModal() const
{
  for (auto iter = modalStack.rbegin(); iter != modalStack.rend(); ++iter) {
    if (*iter && (*iter)->isVisible())
      return *iter;
  }
  return nullptr;
}
