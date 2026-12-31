#include "scene.h"
#include "glshader.h"
#include "pipsystem.h"
#include "ecs/hudelement.h"
#include "ecs/meshrenderer.h"
#include <GLES3/gl3.h>

static const int SHADOW_SIZE = 2048;

Scene::Scene()
: lightDirection({{ -0.5f, 1.5f, -1.f }}), shadowFBO(0), shadowTex(0), outlineFBO(0), outlineTex(0), cameraSize(20)
{
  lightDirection.normalize();

  initShadow();

  PIP->scenes.push_back(this);
}

Scene::~Scene()
{
  auto iter = std::find(PIP->scenes.begin(), PIP->scenes.end(), this);
  if (iter != PIP->scenes.end())
    PIP->scenes.erase(iter);
  if (PIP->currentScene == this)
    PIP->setCurrentScene(nullptr);

  if (shadowTex)
    glDeleteTextures(1, &shadowTex);
  if (shadowFBO)
    glDeleteFramebuffers(1, &shadowFBO);
  if (outlineTex)
    glDeleteTextures(1, &outlineTex);
  if (outlineFBO)
    glDeleteFramebuffers(1, &outlineFBO);
}

Matrix4 Scene::cameraMatrix() const
{
  return vpMatrix;
}

void Scene::applyCamera(GLShader* shader)
{
  shader->setUniform<glUniformMatrix4fv>("view", 1, GL_FALSE, viewMatrix);
  shader->setUniform<glUniformMatrix4fv>("proj", 1, GL_FALSE, projMatrix);
  shader->setUniform<glUniform3f>("lightDir", lightDirection.x(), lightDirection.y(), lightDirection.z());
  shader->setUniform<glUniform3f>("cameraPos", camera.position.x(), camera.position.y(), camera.position.z());
  shader->setUniform<glUniform3f>("viewDir", viewDir.x(), viewDir.y(), viewDir.z());
  shader->setUniform<glUniform1i>("shadowMap", 1);
}

void Scene::update(float deltaTime)
{
  while (!startingEntities.empty()) {
    std::vector<Entity::Handle> toStart;
    toStart.swap(startingEntities);
    for (Entity::Handle& entity : toStart) {
      if (!entity || isRemoving(entity.get()))
        continue;
      entity->start(this);
      sceneEntities.push_back(entity);
    }
  }
  for (Entity::Handle& entity : sceneEntities) {
    if (!entity || isRemoving(entity.get()))
      continue;
    entity->update(deltaTime);
  }
  for (const Entity::Handle& entity : removingEntities) {
    if (!entity)
      continue;

    auto iter = std::find(sceneEntities.begin(), sceneEntities.end(), entity);
    if (iter != sceneEntities.end())
      sceneEntities.erase(iter);

    iter = std::find(startingEntities.begin(), startingEntities.end(), entity);
    if (iter != startingEntities.end())
      startingEntities.erase(iter);
  }
  removingEntities.clear();
  std::erase_if(sceneEntities, [](const Entity::Handle& h) { return !h; });
}

void Scene::setViewRect(const Pip::RectF& rect)
{
  float pixelRatio = PIP->pixelRatio();
  int w = rect.width * pixelRatio;
  int h = rect.height * pixelRatio;
  screen = rect;
  updateView(w, h, cameraSize);
}

void Scene::setViewScale(float size)
{
  updateView(view.width, view.height, size);
}

  //projMatrix = Transform::perspective(nearWidth / 10, nearHeight / 10, 1.f, 100.f);
Matrix4 Scene::cameraMatrix(float nearWidth, float nearHeight) const
{
  return Transform::orthographic(nearWidth, nearHeight, 1.f, 100.f);
}

void Scene::updateView(int w, int h, float size)
{
  cameraSize = size;
  bool changed = int(view.width) != w || int(view.height) != h;
  view.width = w;
  view.height = h;
  float aspect = 1.f * view.width / view.height;
  float nearHeight = size;
  float nearWidth = nearHeight * aspect;
  float minWidth = 27.f / 20.f * size;
  if (nearWidth < minWidth) {
    nearWidth = minWidth;
    nearHeight = minWidth / aspect;
  }
  projMatrix = cameraMatrix(nearWidth, nearHeight);

  if (changed && int(view.width) > 0 && int(view.height) > 0) {
    initOutline();
    for (auto hud : hudElements()) {
      // parented elements will have their updates called by their parents
      if (hud->parentElement())
        continue;
      hud->updateGeometry(true);
    }
  }
}

void Scene::updateCamera()
{
  viewMatrix = camera.matrix().inverted();
  vpMatrix = projMatrix * viewMatrix;

  Pip::Ray ray = viewPointToRay({ 0, 0 });
  float shadowDist = std::numeric_limits<float>::max();
  for (MeshRenderer* r : meshRenderers(false)) {
    if (!r->isBackground)
      continue;
    float dist = r->raycastAABB(ray);
    if (dist >= 0 && dist < shadowDist)
      shadowDist = dist;
  }
  Vector3 shadowCenter = ray.origin + ray.direction * shadowDist;
  Transform lightSource(shadowCenter + lightDirection.normalized() * 60.f);
  lightSource.lookAt(shadowCenter);
  static Matrix4 lightProj = Transform::orthographic(60.0f, 60.0f, 1.0f, 100.0f);
  lightMatrix = lightProj * lightSource.matrix().inverted();

  static const Vector4 viewRay({{ 0, 0, -1, 0 }});
  viewDir = -(vpMatrix.inverted() * viewRay).xyz();
  viewDir.normalize();
}

void Scene::render()
{
  updateCamera();

  glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
  glViewport(0, 0, SHADOW_SIZE, SHADOW_SIZE);
  glClear(GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  bool hasOutline = false;
  for (Renderer* renderer : renderers()) {
    if (renderer->isParentOutlined())
      hasOutline = true;
    renderer->render(this, Renderer::Shadow);
  }

  if (hasOutline) {
    glBindFramebuffer(GL_FRAMEBUFFER, outlineFBO);
    glViewport(0, 0, view.width, view.height);
    static const GLuint zero[4] = { 0, 0, 0, 0 };
    glClearBufferuiv(GL_COLOR, 0, zero);
    glClear(GL_DEPTH_BUFFER_BIT);
    glCullFace(GL_BACK);
    for (Renderer* renderer : renderers()) {
      renderer->render(this, Renderer::OutlineMask);
    }
  }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0, 0, view.width, view.height);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, shadowTex);
  for (Renderer* renderer : renderers()) {
    renderer->render(this, Renderer::Render);
  }
  if (hasOutline) {
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, outlineTex);
    for (Renderer* renderer : renderers()) {
      renderer->render(this, Renderer::Outline);
    }
    glDisable(GL_BLEND);
  }
}

void Scene::renderHUD()
{
  for (HUDElement* element : hudElements()) {
    if (element->parent())
      continue;
    element->render(this);
  }
}

Pip::PointF Scene::viewPointToScreen(const Pip::PointF& pos) const
{
  float x = (pos.x + 1.0f) * 0.5f * screen.width;
  float y = (1.0f - pos.y) * 0.5f * screen.height;
  return Pip::PointF(x, y);
}

Pip::PointF Scene::screenPointToView(const Pip::PointF& pos) const
{
  float x = (pos.x / screen.width) * 2 - 1;
  float y = -(pos.y / screen.height) * 2 + 1;
  return Pip::PointF(x, y);
}

Pip::PointF Scene::worldPointToView(const Vector3& pos) const
{
  Vector4 p = vpMatrix * Vector4(pos, 1.f);
  return Pip::PointF(p.x() / p.w(), p.y() / p.w());
}

Pip::PointF Scene::worldPointToScreen(const Vector3& pos) const
{
  return viewPointToScreen(worldPointToView(pos));
}

Pip::Ray Scene::screenPointToRay(const Pip::PointF& pos) const
{
  return viewPointToRay(screenPointToView(pos));
}

Pip::Ray Scene::viewPointToRay(const Pip::PointF& pos) const
{
  auto [x, y] = pos;
  Matrix4 proj = vpMatrix;
  proj.invert();
  Vector4 near = proj * Vector4({{ x, y, -1, 1 }});
  Vector4 far = proj * Vector4({{ x, y, 1, 1 }});
  near *= 1.f / near.w();
  far *= 1.f / far.w();
  Vector4 dir = far - near;
  dir.normalize();
  return Pip::Ray(near, dir);
}

HUDElement* Scene::elementAt(const Pip::PointF& screenPos) const
{
  int zLevel = -1;
  HUDElement* target = nullptr;
  HUDElement* modal = PIP->activeModal();
  for (HUDElement* child : hudElements()) {
    if (modal && !child->hasParent(modal)) {
      continue;
    }
    if (!child->isVisible() || !child->windowBounds().contains(screenPos)) {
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

MeshRenderer* Scene::meshAt(const Pip::PointF& pos) const
{
  if (PIP->activeModal()) {
    // HUD modals always override meshes
    return nullptr;
  }
  Pip::Ray ray = screenPointToRay(pos);
  MeshRenderer* target = nullptr;
  float closest = std::numeric_limits<float>::max();
  for (MeshRenderer* r : meshRenderers(true)) {
    if (r->mouseIgnore)
      continue;
    float dist = r->raycastAABB(ray);
    if (dist >= 0 && dist < closest) {
      closest = dist;
      target = r;
    }
  }
  return target;
}

Entity* Scene::entityAt(const Pip::PointF& pos) const
{
  HUDElement* hud = elementAt(pos);
  if (hud)
    return hud->entity;
  MeshRenderer* mesh = meshAt(pos);
  if (mesh)
    return mesh->entity;
  return nullptr;
}

std::span<const Entity::Handle> Scene::entities() const
{
  return sceneEntities;
}

void Scene::add(Entity* entity)
{
#ifndef NDEBUG
  if (isRemoving(entity)) {
    std::cerr << "[WARN] cannot add entity pending removal" << std::endl;
    return;
  }
#endif
  if (std::find(sceneEntities.begin(), sceneEntities.end(), entity) != sceneEntities.end())
    return;
  if (std::find(startingEntities.begin(), startingEntities.end(), entity) != startingEntities.end())
    return;
  startingEntities.push_back(entity->handle());

  for (Entity* child : entity->children()) {
    add(child);
  }
}

bool Scene::isRemoving(Entity* entity) const
{
  return std::find(removingEntities.begin(), removingEntities.end(), entity) != removingEntities.end();
}

void Scene::remove(Entity* entity)
{
  auto iter = std::find(removingEntities.begin(), removingEntities.end(), entity);
  if (iter != removingEntities.end())
    return; // already scheduled

  iter = std::find(sceneEntities.begin(), sceneEntities.end(), entity);
  if (iter != sceneEntities.end()) {
    removingEntities.push_back(entity->handle());
    return;
  }

  iter = std::find(startingEntities.begin(), startingEntities.end(), entity);
  if (iter != startingEntities.end()) {
    removingEntities.push_back(entity->handle());
    return;
  }
}

detail::ComponentView<HUDElement> Scene::hudElements() const
{
  return components<HUDElement>();
}

detail::ComponentView<Renderer> Scene::renderers() const
{
  return components<Renderer>();
}

detail::ComponentViewFunc<MeshRenderer> Scene::meshRenderers(bool fromMouse) const
{
  static const std::function<bool(MeshRenderer*)> mousePredicate = [](MeshRenderer* c) {
    return c && !c->mouseIgnore;
  };
  static const std::function<bool(MeshRenderer*)> noMousePredicate = [](MeshRenderer* c) {
    return c;
  };
  return sceneEntities |
    std::views::transform(+[](const Entity::Handle& e) -> MeshRenderer* {
      Renderer* r = e ? e->component<Renderer>() : nullptr;
      return dynamic_cast<MeshRenderer*>(r);
    }) |
    std::views::filter(fromMouse ? mousePredicate : noMousePredicate);
}

void Scene::initShadow()
{
  glGenFramebuffers(1, &shadowFBO);
  glGenTextures(1, &shadowTex);

  glBindTexture(GL_TEXTURE_2D, shadowTex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, SHADOW_SIZE, SHADOW_SIZE, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);

#ifdef __EMSCRIPTEN__
  // WebGL 2.0 doesn't support the combination of linear filtering + hardware PCF + in-shader texel inspection
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
#else
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
#endif
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowTex, 0);

  GLenum none = GL_NONE;
  glDrawBuffers(1, &none);
  glReadBuffer(GL_NONE);

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Scene::initOutline()
{
  if (!outlineFBO) {
    glGenFramebuffers(1, &outlineFBO);
    glGenTextures(1, &outlineTex);
  }

  glBindTexture(GL_TEXTURE_2D, outlineTex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8UI, int(view.width), int(view.height), 0, GL_RED_INTEGER, GL_UNSIGNED_BYTE, nullptr);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glBindFramebuffer(GL_FRAMEBUFFER, outlineFBO);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, outlineTex, 0);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
