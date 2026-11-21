#include "scene.h"
#include "dieentity.h"
#include "glshader.h"
#include "hudelement.h"
#include "meshrenderer.h"
#include "pipsystem.h"
#include <GLES3/gl3.h>

static const int SHADOW_SIZE = 2048;

Scene::Scene()
: lightDirection({{ -0.5f, 1.5f, -1.f }})
{
  lightDirection.normalize();

  initShadow();

  PIP->scenes.push_back(this);
  camera.position.x() = -10;
  camera.position.y() = 15;
  camera.position.z() = 0;
  camera.setEulerAngles(M_PI / -4, M_PI / -4, 0);

  Entity* field = new Entity();
  MeshRenderer* fr = new MeshRenderer(field, "res/field.obj");
  fr->isBackground = true;
  field->transform.position.x() = 0;
  field->transform.position.y() = -1;
  field->transform.position.z() = -11.5;
  add(field);

  for (int i = -2; i <= 2; i++) {
    DieEntity* die = new DieEntity();
    die->transform.position.x() = 3 * i;
    die->transform.position.y() = 1;
    add(static_cast<Entity*>(die));
  }
}

Scene::~Scene()
{
  auto iter = std::find(PIP->scenes.begin(), PIP->scenes.end(), this);
  if (iter != PIP->scenes.end())
    PIP->scenes.erase(iter);

  if (shadowTex)
    glDeleteTextures(1, &shadowTex);
  if (shadowFBO)
    glDeleteFramebuffers(1, &shadowFBO);
}

Matrix4 Scene::cameraMatrix() const
{
  return vpMatrix;
}

void Scene::applyCamera(BoundShader* shader)
{
  glUniformMatrix4fv(shader->uniform("view"), 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(shader->uniform("proj"), 1, GL_FALSE, projMatrix);
  glUniform3f(shader->uniform("lightDir"), lightDirection.x(), lightDirection.y(), lightDirection.z());
  glUniform3f(shader->uniform("cameraPos"), camera.position.x(), camera.position.y(), camera.position.z());
  glUniform1i(shader->uniform("shadowMap"), 1);
}

void Scene::update(float deltaTime)
{
  for (Entity* entity : startingEntities) {
    entity->start();
    sceneEntities.push_back(entity);
  }
  startingEntities.clear();
  for (Entity* entity : entities()) {
    entity->update(deltaTime);
  }
}

void Scene::setViewRect(const Pip::RectF& rect)
{
  view = rect;
  float aspect = 1.f * view.width / view.height;
  float nearHeight = 20.0f;
  float nearWidth = nearHeight * aspect;
  if (nearWidth < 27.f) {
    nearWidth = 27.f;
    nearHeight = nearWidth / aspect;
  }
  // projMatrix = Transform::perspective(nearWidth, nearHeight, 1.f, 100.f);
  projMatrix = Transform::orthographic(nearWidth, nearHeight, 1.f, 100.f);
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
}

void Scene::render()
{
  updateCamera();

  glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
  glViewport(0, 0, SHADOW_SIZE, SHADOW_SIZE);
  glClear(GL_DEPTH_BUFFER_BIT);
  glCullFace(GL_BACK);
  for (Renderer* renderer : renderers()) {
    renderer->render(this, Renderer::Shadow);
  }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0, 0, view.width, view.height);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glCullFace(GL_BACK);
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, shadowTex);
  for (Renderer* renderer : renderers()) {
    renderer->render(this, Renderer::Render);
  }
}

void Scene::renderHUD()
{
  for (HUDElement* element : hudElements()) {
    element->render(this);
  }
}

Pip::PointF Scene::viewPointToScreen(const Pip::PointF& pos) const
{
  float x = (pos.x + 1.0f) * 0.5f * view.width;
  float y = (1.0f - pos.y) * 0.5f * view.height;
  return Pip::PointF(x, y);
}

Pip::PointF Scene::screenPointToView(const Pip::PointF& pos) const
{
  float x = (pos.x / view.width) * 2 - 1;
  float y = -(pos.y / view.height) * 2 + 1;
  return Pip::PointF(x, y);
}

Pip::Ray Scene::screenPointToRay(const Pip::PointF& pos) const
{
  return viewPointToRay(screenPointToView(pos));
}

Pip::Ray Scene::viewPointToRay(const Pip::PointF& pos) const
{
  auto [x, y] = pos;
  Matrix4 proj = vpMatrix.inverted();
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
  for (HUDElement* child : hudElements()) {
    if (!child->windowBounds().contains(screenPos)) {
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

std::span<Entity* const> Scene::entities() const
{
  return std::span<Entity* const>(sceneEntities.begin(), sceneEntities.end());
}

void Scene::add(Entity* entity)
{
  if (std::find(sceneEntities.begin(), sceneEntities.end(), entity) != sceneEntities.end())
    return;
  if (std::find(startingEntities.begin(), startingEntities.end(), entity) != startingEntities.end())
    return;
  startingEntities.push_back(entity);
}

void Scene::remove(Entity* entity)
{
  auto iter = std::find(sceneEntities.begin(), sceneEntities.end(), entity);
  if (iter != sceneEntities.end())
    sceneEntities.erase(iter);

  iter = std::find(startingEntities.begin(), startingEntities.end(), entity);
  if (iter != startingEntities.end())
    startingEntities.erase(iter);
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
  std::function<bool(MeshRenderer*)> predicate = [fromMouse](MeshRenderer* c) {
    return c && (!fromMouse || !c->mouseIgnore);
  };
  return sceneEntities |
    std::views::transform(+[](Entity* e) -> MeshRenderer* {
      Renderer* r = e->component<Renderer>();
      return dynamic_cast<MeshRenderer*>(r);
    }) |
    std::views::filter(predicate);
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
