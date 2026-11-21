#include "scene.h"
#include "dieentity.h"
#include "glshader.h"
#include "hudelement.h"
#include "meshrenderer.h"
#include "pipsystem.h"
#include <GLES3/gl3.h>

Scene::Scene()
{
  PIP->scenes.push_back(this);
  camera.position.x() = -10;
  camera.position.y() = 15;
  camera.position.z() = 0;
  camera.setEulerAngles(M_PI / -4, M_PI / -4, 0);

  Entity* field = new Entity();
  MeshRenderer* fr = new MeshRenderer(field, "res/field.obj");
  fr->setShader(GLShader::loadCached("ramp"));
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
}

Matrix4 Scene::cameraMatrix() const
{
  return vpMatrix;
}

void Scene::applyCamera(BoundShader* shader)
{
  glUniformMatrix4fv(shader->uniform("view"), 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(shader->uniform("proj"), 1, GL_FALSE, projMatrix);
  glUniform3f(shader->uniform("lightDir"), 0.5f, 1.5f, -1.f);
  glUniform3f(shader->uniform("cameraPos"), camera.position.x(), camera.position.y(), camera.position.z());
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
}

void Scene::render()
{
  updateCamera();
  for (Renderer* renderer : renderers()) {
    renderer->render(this);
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
  for (MeshRenderer* _r : meshRenderers(true)) {
    MeshRenderer* r = dynamic_cast<MeshRenderer*>(_r);
    if (!r || r->mouseIgnore)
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
