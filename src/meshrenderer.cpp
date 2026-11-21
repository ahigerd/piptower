#include "meshrenderer.h"
#include "glshader.h"
#include "mesh.h"
#include "pipsystem.h"
#include "scene.h"

MeshRenderer::MeshRenderer(Entity* entity, Mesh* mesh)
: Renderer(entity), mesh(mesh), mouseIgnore(false)
{
  // initializers only
}

MeshRenderer::MeshRenderer(Entity* entity, const std::string& path)
: Renderer(entity), mesh(Mesh::loadCached(path)), mouseIgnore(false)
{
  // initializers only
}

void MeshRenderer::setShader(GLShader* shader)
{
  this->shader = shader->bind();
}

Pip::AABB MeshRenderer::aabb() const
{
  if (!mesh)
    return Pip::AABB();

  auto aabb = mesh->aabb();

  auto [sx, sy, sz] = entity->transform.scale;
  auto [cx, cy, cz] = aabb.center();
  Vector4 q = entity->transform.orientation.normalized();

  Vector3 c({{ cx * sx, cy * sy, cz * sz }});
  Vector3 e({{
    aabb.width * .5f * std::abs(sx),
    aabb.height * .5f * std::abs(sy),
    aabb.depth * .5f * std::abs(sz),
  }});

  Vector3 basisX = Pip::vRight.rotated(q);
  Vector3 basisY = Pip::vUp.rotated(q);
  Vector3 basisZ = Pip::vBack.rotated(q);

  Vector3 wc = c.rotated(q) + entity->transform.position;
  Vector3 we({{
    std::abs(basisX.x()) * e.x() + std::abs(basisY.x()) * e.y() + std::abs(basisZ.x()) * e.z(),
    std::abs(basisX.y()) * e.x() + std::abs(basisY.y()) * e.y() + std::abs(basisZ.y()) * e.z(),
    std::abs(basisX.z()) * e.x() + std::abs(basisY.z()) * e.y() + std::abs(basisZ.z()) * e.z()
  }});

  Vector3 min = wc - we;
  Vector3 size = we * 2.0f;
  return Pip::AABB(min.x(), min.y(), min.z(), size.x(), size.y(), size.z());
}

Pip::RectF MeshRenderer::screenRect() const
{
  if (!mesh)
    return Pip::RectF();

  Pip::AABB aabb = mesh->aabb();
  Matrix4 mvp = PIP->currentScene->cameraMatrix() * entity->transform.matrix();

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

float MeshRenderer::raycastAABB(const Pip::Ray& ray) const
{
  if (!mesh)
    return -1.0f;

  Vector4 rot = entity->transform.orientation.inverted();
  auto [sx, sy, sz] = entity->transform.scale;

  Vector3 origin = (ray.origin - entity->transform.position).rotated(rot);
  origin.x() /= sx;
  origin.y() /= sy;
  origin.z() /= sz;

  Vector3 dir = ray.direction.rotated(rot);
  dir.x() /= sx;
  dir.y() /= sy;
  dir.z() /= sz;

  Pip::AABB aabb = mesh->aabb();
  Vector3 minPt({{ aabb.x, aabb.y, aabb.z }});
  Vector3 maxPt({{ aabb.x + aabb.width, aabb.y + aabb.height, aabb.z + aabb.depth }});

  float tMin = 0.0f;
  float tMax = std::numeric_limits<float>::max();

  for (int i = 0; i < 3; i++) {
    float o = origin.data[0][i];
    float d = dir.data[0][i];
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



void MeshRenderer::onRender()
{
  // If no mesh, or no mesh loaded, don't draw anything
  if (!mesh || !*mesh)
    return;

  if (!shader)
    setShader(GLShader::loadCached("basic"));

  auto u = shader->use();

  glUniformMatrix4fv(shader->uniform("model"), 1, GL_FALSE, entity->transform.matrix());
  glUniformMatrix3fv(shader->uniform("normMtx"), 1, GL_FALSE, entity->transform.normalMatrix());
  PIP->currentScene->applyCamera(shader.get());
  mesh->draw(shader.get(), "pos", "norm");
}
