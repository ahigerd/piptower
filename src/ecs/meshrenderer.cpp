#include "meshrenderer.h"
#include "glshader.h"
#include "mesh.h"
#include "mousebuttonlistener.h"
#include "mousemovelistener.h"
#include "pipsystem.h"
#include "scene.h"

MeshRenderer::MeshRenderer(Entity* entity, Mesh* mesh)
: Renderer(entity), mesh(mesh), selectedMaterials(nullptr)
{
  // initializers only
}

MeshRenderer::MeshRenderer(Entity* entity, const std::string& path)
: MeshRenderer(entity, Mesh::loadCached(path))
{
  // forwarded initializers only
}

void MeshRenderer::onStart(Scene*)
{
  MouseMoveListener* mm = entity->dynamicAncestor<MouseMoveListener>();
  if (mm) {
    mouseIgnore = false;
  } else {
    MouseButtonListener* mb = entity->dynamicAncestor<MouseButtonListener>();
    if (mb) {
      mouseIgnore = false;
    }
  }
}

Pip::AABB MeshRenderer::aabb() const
{
  if (!mesh)
    return Pip::AABB();

  Pip::AABB aabb = shapeName.empty() ? mesh->aabb() : mesh->aabb(shapeName);
  Matrix4 mtx = entity->transform.matrix(origin);

  Vector3 c = (mtx * Vector4(aabb.center(), 1.f)).xyz();
  Vector3 e = (mtx.abs() * Vector4(aabb.extents(), 0.f)).xyz();
  return Pip::AABB(c - e, c + e);
}

Pip::RectF MeshRenderer::screenRect() const
{
  if (!mesh)
    return Pip::RectF();

  Pip::AABB aabb = shapeName.empty() ? mesh->aabb() : mesh->aabb(shapeName);
  Matrix4 mvp = PIP->currentScene->cameraMatrix() * entity->transform.matrix(origin);

  Vector3 p0({{ aabb.x, aabb.y, aabb.z }});
  Vector3 p1({{ aabb.x + aabb.width, aabb.y + aabb.height, aabb.z + aabb.depth }});

  Vector4 corners[] = {
    {{ p0.x(), p0.y(), p0.z(), 1 }},
    {{ p1.x(), p0.y(), p0.z(), 1 }},
    {{ p0.x(), p1.y(), p0.z(), 1 }},
    {{ p1.x(), p1.y(), p0.z(), 1 }},
    {{ p0.x(), p0.y(), p1.z(), 1 }},
    {{ p1.x(), p0.y(), p1.z(), 1 }},
    {{ p0.x(), p1.y(), p1.z(), 1 }},
    {{ p1.x(), p1.y(), p1.z(), 1 }},
  };

  using FLOAT = std::numeric_limits<float>;
  float minX = FLOAT::max(), maxX = FLOAT::lowest();
  float minY = minX, maxY = maxX;
  int visible = 8;

  float vw = PIP->width();
  float vh = PIP->height();

  for (const Vector4& c : corners) {
    Vector4 clip = mvp * c;
    if (clip.w() <= 0.0001f) {
      if (--visible <= 0)
        return Pip::RectF();
      clip.w() = 0.0001f;
    }
    clip *= 1.f / clip.w();

    float sx = (clip.x() * .5f + .5f) * vw;
    float sy = (1.f - (clip.y() * .5f + .5f)) * vh;

    if (sx < minX)
      minX = sx;
    if (sy < minY)
      minY = sy;
    if (sx > maxX)
      maxX = sx;
    if (sy > maxY)
      maxY = sy;
  }

  return Pip::RectF(minX, minY, maxX - minX, maxY - minY);
}

float MeshRenderer::raycastAABB(const Pip::Ray& globalRay) const
{
  if (!mesh)
    return -1.0f;

  Matrix4 mtx = entity->transform.matrix(origin);
  mtx.invert();
  Pip::Ray ray(mtx * Vector4(globalRay.origin, 1.f), mtx * Vector4(globalRay.direction, 0.f));

  Pip::AABB aabb = shapeName.empty() ? mesh->aabb() : mesh->aabb(shapeName);
  Vector3 minPt({{ aabb.x, aabb.y, aabb.z }});
  Vector3 maxPt({{ aabb.x + aabb.width, aabb.y + aabb.height, aabb.z + aabb.depth }});

  float tMin = 0.0f;
  float tMax = std::numeric_limits<float>::max();

  for (int i = 0; i < 3; i++) {
    float o = ray.origin.data[0][i];
    float d = ray.direction.data[0][i];
    float bMin = minPt.data[0][i];
    float bMax = maxPt.data[0][i];

    if (std::abs(d) < 1e-6f) {
      if (o < bMin || o > bMax)
        return -1.0f;
    } else {
      float t1 = (bMin - o) / d;
      float t2 = (bMax - o) / d;
      if (t1 > t2)
        std::swap(t1, t2);

      if (t1 > tMin)
        tMin = t1;
      if (t2 < tMax)
        tMax = t2;
      if (tMin > tMax)
        return -1.0f;
    }
  }

  return tMin;
}

Pip::Ray::Hit MeshRenderer::raycast(const Pip::Ray& globalRay) const
{
  if (!mesh)
    return {};

  Matrix4 inv = entity->transform.matrix(origin);
  inv.invert();

  Pip::Ray ray(inv * Vector4(globalRay.origin, 1.f), inv * Vector4(globalRay.direction, 0.f));
  return mesh->raycast(ray, shapeName);
}

void MeshRenderer::onRender(Scene* scene, GLShader* shader)
{
  // If no mesh, or no mesh loaded, don't draw anything
  if (!mesh || !*mesh)
    return;

  shader->setUniform<glUniformMatrix3fv>("normMtx", 1, GL_FALSE, entity->transform.normalMatrix());
  setUniforms(shader);
  if (shapeName.empty()) {
    mesh->draw(shader, getMaterials());
  } else {
    mesh->draw(shapeName, shader, getMaterials());
  }
}

void MeshRenderer::onRenderOutline(Scene* scene, GLShader* shader)
{
  if (outlineWidth <= 0) {
    return;
  }
  Pip::RectF rect = entity->screenRect();
  float ow = outlineWidth * PIP->width() / 800.0f;
  if (ow < 1)
    ow = 1;
  float x0 = (rect.x - ow) / PIP->width();
  float y0 = (rect.y - ow) / PIP->height();
  float x1 = (rect.x + rect.width + ow) / PIP->width();
  float y1 = (rect.y + rect.height + ow) / PIP->height();
  if (x0 < 0)
    x0 = 0;
  if (y0 < 0)
    y0 = 0;
  if (x1 > 1)
    x1 = 1;
  if (y1 > 1)
    y1 = 1;
  // skip if offscreen
  if (x1 <= x0 || y1 <= y0) {
    return;
  }
  shader->setUniform<glUniform4f>("rect", x0 * 2 - 1, 1 - y1 * 2, x1 * 2 - 1, 1 - y0 * 2);
  shader->setUniform<glUniform1f>("width", ow);
  shader->setUniform<glUniform1ui>("entityID", outlineIndex);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

bool MeshRenderer::isOutlined() const
{
  return outlineWidth > 0 && Renderer::isOutlined();
}

void MeshRenderer::setOutline(float width, const Vector4& color)
{
  if (color.w() >= 0)
    outlineColor = color;
  outlineWidth = width;
  if (width > 0 && !outlineShader)
    outlineShader = GLShader::loadCached("outline");
}

const Pip::MaterialSet* MeshRenderer::getMaterials() const
{
  if (selectedMaterials)
    return selectedMaterials;
  if (uniformParent) {
    MeshRenderer* p = dynamic_cast<MeshRenderer*>(uniformParent);
    if (p)
      return p->getMaterials();
  }
  if (mesh)
    return &mesh->materials();
  return nullptr;
}
