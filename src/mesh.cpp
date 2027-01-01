#include "mesh.h"
#include "glshader.h"
#include "ecs/meshrenderer.h"
#include <GLES3/gl3.h>
#include <iostream>
#include <map>
#include <memory>

static std::map<std::string, std::unique_ptr<Mesh>> meshCache;

Mesh* Mesh::loadCached(const std::string& path)
{
  auto iter = meshCache.find(path);
  if (iter != meshCache.end())
    return iter->second.get();

  auto mesh = std::make_unique<Mesh>();
  mesh->load(path);

  Mesh* result = mesh.get();
  meshCache[path] = std::move(mesh);
  return result;
}

Mesh::operator bool() const
{
  return !shapes.empty();
}

bool Mesh::load(const std::string& path)
{
  shapes.clear();
  mats.clear();

  tinyobj::OptLoadConfig config;
  config.triangulate = true;
  config.num_threads = -1;

  Pip::MeshAttrib attrib;
  std::vector<Pip::MeshShape> tolShapes;
  std::string warn, err;
  bool ok = tinyobj::LoadObjOpt(&attrib, &tolShapes, &mats, &warn, &err, path.c_str(), "res/", config);

  if (!warn.empty())
    std::cerr << "[WARN] " << path << ": " << warn << std::endl;

  if (!ok) {
    std::cerr << "[ERROR] " << path << ": " << err << std::endl;
    return false;
  }

  if (tolShapes.empty()) {
    return true;
  }

  // TODO: rewrite to use an element array
  int offset = 0;
  const auto& vs = attrib.vertices;
  const auto& ns = attrib.normals;
  const auto& uvs = attrib.texcoords;
  const auto& ws = attrib.texcoord_ws;
  int shapeIndex = 0;
  for (const auto& shape : tolShapes) {
    if (shape.mesh.indices.empty()) {
      continue;
    }
    std::string shapeName = shape.name;
    if (shapeName.empty())
      shapeName = "shape_" + std::to_string(shapeIndex++);
    Shape& meshShape = shapes[shapeName];
    std::size_t numFaces = shape.mesh.material_ids.size();
    for (std::size_t i = 0; i < numFaces; i++) {
      int matId = shape.mesh.material_ids[i];
      MeshBuffers& mesh = meshShape.meshes[matId];
      for (std::size_t v = 0; v < 3; v++) {
        const auto& idx = shape.mesh.indices[3 * i + v];
        int base = 3 * idx.vertex_index;
        mesh.vertices.emplace_back(Vector3({{ vs[base], vs[base + 1], vs[base + 2] }}));

        if (idx.normal_index >= 0) {
          base = 3 * idx.normal_index;
          mesh.normals.emplace_back(Vector3({{ ns[base], ns[base + 1], ns[base + 2] }}));
        }

        if (idx.texcoord_index >= 0) {
          base = 2 * idx.texcoord_index;
          mesh.uv.emplace_back(Vector2({{ uvs[base], uvs[base + 1] }}));
        }
      }
    }
    for (auto& [_, mesh] : meshShape.meshes)
      mesh.fillTangents();
  }

  return true;
}

void Mesh::draw(MeshRenderer* mr)
{
  draw(mr, mr->shader);
}

void Mesh::draw(MeshRenderer* mr, GLShader* shader)
{
  const Pip::MaterialSet* mats = mr->getMaterials();
  for (auto& [_, shape] : shapes) {
    draw(shape, mr, shader, mats);
  }
}

void Mesh::draw(const std::string& shape, MeshRenderer* mr)
{
  draw(shape, mr, mr->shader);
}

void Mesh::draw(const std::string& shape, MeshRenderer* mr, GLShader* shader)
{
  auto iter = shapes.find(shape);
  if (iter != shapes.end())
    draw(iter->second, mr, shader, mr->getMaterials());
}

void Mesh::draw(Mesh::Shape& shape, MeshRenderer* mr, GLShader* shader, const Pip::MaterialSet* _mats)
{
  const Pip::MaterialSet& mats = _mats ? *_mats : this->mats;
  for (auto& [matId, mesh] : shape.meshes) {
    if (matId >= 0 && matId < mats.size()) {
      auto [r, g, b] = mats[matId].diffuse;
      auto [sr, sg, sb] = mats[matId].specular;
      shader->setUniform<glUniform3f>("color", r, g, b);
      shader->setUniform<glUniform3f>("specular", sr, sg, sb);
      shader->setUniform<glUniform1f>("shiny", mats[matId].shininess);
    }
    if (mesh.bind(mr, shader)) {
      if (mr->instanceModels.count() > 0) {
        glDrawArraysInstanced(GL_TRIANGLES, 0, mesh.vertices.count(), mr->instanceModels.count());
      } else {
        glDrawArrays(GL_TRIANGLES, 0, mesh.vertices.count());
      }
    }
  }
  glBindVertexArray(0);
}

Pip::AABB Mesh::aabb() const
{
  if (shapes.empty())
    return Pip::AABB();

  if (!cachedAabb) {
    for (const auto& [_, shape] : shapes) {
      cachedAabb.unite(aabb(shape));
    }
  }
  return cachedAabb;
}

Pip::AABB Mesh::aabb(const std::string& shape) const
{
  if (shapes.empty())
    return Pip::AABB();

  auto iter = shapes.find(shape);
  if (iter == shapes.end())
    return Pip::AABB();

  return aabb(iter->second);
}

Pip::AABB Mesh::aabb(const Shape& shape) const
{
  if (shape.cachedAabb.width == 0) {
    using FLOAT = std::numeric_limits<float>;
    float x0 = FLOAT::max(), y0 = FLOAT::max(), z0 = FLOAT::max();
    float x1 = FLOAT::lowest(), y1 = FLOAT::lowest(), z1 = FLOAT::lowest();

    for (const auto& [_, mesh] : shape.meshes) {
      for (const auto& v : mesh.vertices) {
        auto [x, y, z] = v;
        if (x < x0)
          x0 = x;
        if (x > x1)
          x1 = x;
        if (y < y0)
          y0 = y;
        if (y > y1)
          y1 = y;
        if (z < z0)
          z0 = z;
        if (z > z1)
          z1 = z;
      }
    }

    shape.cachedAabb = Pip::AABB(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0);
  }
  return shape.cachedAabb;
}

Pip::AABB Mesh::tightAABB(const Matrix4& transform) const
{
  if (shapes.empty())
    return Pip::AABB();

  Pip::AABB result;
  for (const auto& [_, shape] : shapes) {
    result.unite(tightAABB(shape, transform));
  }
  return result;
}

Pip::AABB Mesh::tightAABB(const std::string& shape, const Matrix4& transform) const
{
  if (shapes.empty())
    return Pip::AABB();

  auto iter = shapes.find(shape);
  if (iter == shapes.end())
    return Pip::AABB();

  return tightAABB(iter->second, transform);
}


Pip::AABB Mesh::tightAABB(const Mesh::Shape& shape, const Matrix4& transform) const
{
  using FLOAT = std::numeric_limits<float>;
  float x0 = FLOAT::max(), y0 = FLOAT::max(), z0 = FLOAT::max();
  float x1 = FLOAT::lowest(), y1 = FLOAT::lowest(), z1 = FLOAT::lowest();

  for (const auto& [_, mesh] : shape.meshes) {
    for (const auto& v : mesh.vertices) {
      auto [x, y, z, _] = transform * Vector4(v, 1.f);
      if (x < x0)
        x0 = x;
      if (x > x1)
        x1 = x;
      if (y < y0)
        y0 = y;
      if (y > y1)
        y1 = y;
      if (z < z0)
        z0 = z;
      if (z > z1)
        z1 = z;
    }
  }

  return Pip::AABB(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0);
}

Pip::Ray::Hit Mesh::raycast(const Pip::Ray& ray, const std::string& shapeName) const
{
  float inf = std::numeric_limits<float>::max();
  Pip::Ray::Hit hit;
  for (const auto& [name, shape] : shapes) {
    if (shapeName.empty() || shapeName == name) {
      for (const auto& [_, submesh] : shape.meshes) {
        int nv = submesh.vertices.count();
        for (int i = 0; i + 2 < nv; i += 3) {
          const Vector3& v0 = submesh.vertices[i];
          const Vector3& v1 = submesh.vertices[i + 1];
          const Vector3& v2 = submesh.vertices[i + 2];
          Pip::Ray::Hit candidate = ray.raycast(v0, v1, v2);
          if (!candidate)
            continue;
          if (!hit || candidate.distance < hit.distance)
            hit = candidate;
        }
      }
    }
  }
  return hit;
}

Mesh::MeshBuffers::~MeshBuffers()
{
  if (vao && !PipSystem::isShuttingDown()) {
    glDeleteVertexArrays(1, &vao);
  }
}

void Mesh::MeshBuffers::fillTangents()
{
  std::size_t count = vertices.count();
  if (count == 0 || uv.count() < count || normals.count() < count) {
    return;
  }

  for (std::size_t i = 2; i < count; i += 3) {
    Vector3 edge1 = vertices[i] - vertices[i - 2];
    Vector3 edge2 = vertices[i - 1] - vertices[i - 2];

    auto [du1, dv1] = uv[i] - uv[i - 2];
    auto [du2, dv2] = uv[i - 1] - uv[i - 2];

    float d = (du1 * dv2 - du2 * dv1);
    float r = std::abs(d) > 1e-8f ? 1.0f / d : 0.0f;
    Vector3 t = (edge1 * dv2 - edge2 * dv1) * r;
    Vector3 b = (edge2 * du1 - edge1 * du2) * r;

    for (std::size_t v = 0; v < 3; v++) {
      const Vector3& n = normals[i + v - 2];

      Vector3 tangent = t - n * n.dot(t);
      if (tangent.lengthSquared() > 1e-8f) {
        tangent.normalize();
      } else {
        Vector3 axis = (std::abs(n.x()) < 0.9f) ? Pip::vRight : Pip::vUp;
        tangent = n.cross(axis).normalized();
      }

      float w = (n.cross(tangent).dot(b) < 0.0f) ? -1.0f : 1.0f;
      tangents.emplace_back(tangent, w);
    }
  }
}

static void bindVBO(int pos, GLBufferBase& buffer, bool instanced)
{
  if (!buffer.count() || pos < 0)
    return;

  if (GLuint(buffer)) {
    buffer.update();
  } else {
    buffer.bind();
    int stride = buffer.strideBytes();
    int size = buffer.elementSize();
    for (std::intptr_t offset = 0; offset < size; offset += stride) {
      glEnableVertexAttribArray(pos);
      glVertexAttribPointer(pos, buffer.strideCount(), buffer.elementType(), GL_FALSE, size, (void*)offset);
      if (instanced) {
        glVertexAttribDivisor(pos, 1);
      }
      pos++;
    }
    buffer.release();
  }
}

bool Mesh::MeshBuffers::bind(MeshRenderer* mr, GLShader* shader)
{
  if (!vao) {
    glGenVertexArrays(1, &vao);
  }
  glBindVertexArray(vao);
  bindVBO(shader->attribute("pos"), vertices, false);
  bindVBO(shader->attribute("norm"), normals, false);
  bindVBO(shader->attribute("uv"), uv, false);
  bindVBO(shader->attribute("tangent"), tangents, false);
  bindVBO(shader->attribute("model"), mr->instanceModels, true);
  bindVBO(shader->attribute("normMtx"), mr->instanceNorms, true);

#ifdef NDEBUG
  return true;
#else
  return !PipSystem::glError();
#endif
}
