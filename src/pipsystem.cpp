#include "pipsystem.h"
#include "event.h"
#include "glshader.h"
#include "hudelement.h"
#include "mesh.h"
#include "mousemovelistener.h"
#include "renderer.h"
#include "transform.h"
#include <GLFW/glfw3.h>
#include <GLES3/gl3.h>
#include <algorithm>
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

  std::srand(std::time(nullptr));

  glfwSetErrorCallback([](int error, const char* desc) { PipSystem_instance->onError(error, desc); });

  glfwInit();

  window = glfwCreateWindow(800, 600, "Pip's Tower", nullptr, nullptr);
  glfwMakeContextCurrent(window);
  glfwSetMouseButtonCallback(window, onMouseButton);

  float _;
  glfwGetWindowContentScale(window, &pixelRatio, &_);

  nvgCtx = nvgCreateGLES3(NVG_ANTIALIAS);

  camera.position.y() = 10;
  camera.position.z() = 10;
  projMatrix = Transform::perspective(2, 2, 1, 100);

  // precache shader
  GLShader::loadCached("basic");

  for (int i = -2; i <= 2; i++) {
    DieEntity* die = new DieEntity();
    die->transform.position.x() = 3 * i;
    add(die);
    if (i == 0)
      PIP->camera.lookAt(die->transform);
  }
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
  glfwGetFramebufferSize(window, &viewWidth, &viewHeight);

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

  for (Entity* entity : entities) {
    entity->update(deltaTime);
  }

  viewMatrix = camera.matrix().inverted();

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

void PipSystem::add(Entity* entity)
{
  entities.push_back(entity);
  add(entity->component<HUDElement>());
  add(entity->component<Renderer>());
}

void PipSystem::remove(Entity* entity)
{
  auto iter = std::find(entities.begin(), entities.end(), entity);
  if (iter != entities.end())
    entities.erase(iter);
}

void PipSystem::add(HUDElement* hud)
{
  if (!hud)
    return;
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
  if (!renderer)
    return;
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

void PipSystem::applyCamera(BoundShader* shader)
{
  glUniformMatrix4fv(shader->uniform("view"), 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(shader->uniform("proj"), 1, GL_FALSE, projMatrix);
  glUniform3f(shader->uniform("lightDir"), 1.f, 1.f, 1.f);
}
